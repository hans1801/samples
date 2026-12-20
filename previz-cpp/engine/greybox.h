// greybox.h — tiny CPU 3D renderer for planning AI-video shots as a grey box.
// One header, no dependencies except FFmpeg on the PATH (used to write MP4/PNG).
// Units: metres, Y is up, +Z is "forward" along the main road. 24 fps by default.
//
// A film is: a scene (a function that places shapes for time t) + a list of shots
// (start/end frame + a camera function). See films/chase/film.cpp for a full example.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

#ifdef _WIN32
#define GB_POPEN _popen
#define GB_PCLOSE _pclose
#define GB_WMODE "wb"
#else
#define GB_POPEN popen
#define GB_PCLOSE pclose
#define GB_WMODE "w"
#endif

namespace gb {

constexpr double PI = 3.14159265358979323846;
inline double deg(double d) { return d * PI / 180.0; }

// ---------- math ----------
struct V3 {
  double x = 0, y = 0, z = 0;
  V3() {}
  V3(double X, double Y, double Z) : x(X), y(Y), z(Z) {}
  V3 operator+(const V3& o) const { return {x + o.x, y + o.y, z + o.z}; }
  V3 operator-(const V3& o) const { return {x - o.x, y - o.y, z - o.z}; }
  V3 operator*(double s) const { return {x * s, y * s, z * s}; }
};
inline double dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline double len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { double l = len(a); return l > 1e-12 ? a * (1.0 / l) : V3(0, 0, 0); }
inline double lerp(double a, double b, double t) { return a + (b - a) * t; }
inline V3 lerp(V3 a, V3 b, double t) { return a + (b - a) * t; }
inline double clamp01(double t) { return t < 0 ? 0 : (t > 1 ? 1 : t); }
// Smooth 0..1 ramp between t0 and t1 (ease in and out). Use it for every move.
inline double ease(double t, double t0, double t1) {
  double u = clamp01((t - t0) / (t1 - t0));
  return u * u * (3 - 2 * u);
}

struct Col { double r, g, b; };
// Flat colours: give each main object its own one, and say what it means in the video-model prompt.
namespace C {
const Col sky{0.78, 0.82, 0.88}, ground{0.62, 0.62, 0.60}, road{0.30, 0.30, 0.32},
    white{0.95, 0.95, 0.95}, building{0.80, 0.80, 0.78}, red{0.85, 0.12, 0.10},
    black{0.12, 0.12, 0.14}, yellow{0.95, 0.75, 0.10}, blue{0.20, 0.45, 0.85},
    water{0.35, 0.55, 0.70}, green{0.25, 0.60, 0.30}, orange{0.95, 0.50, 0.10},
    purple{0.55, 0.30, 0.75}, steel{0.50, 0.56, 0.62}, skin{0.85, 0.68, 0.55};
}

// ---------- scene ----------
struct Tri { V3 a, b, c; Col col; bool glow = false; };  // glow = no shading (lights, screens, fire)

// Placement of a shape: position, yaw (turn left/right), pitch (nose up/down), roll.
struct Pose {
  V3 pos;
  double yaw = 0, pitch = 0, roll = 0;  // radians
  V3 apply(V3 p) const {
    // roll (Z), pitch (X), yaw (Y), then move
    double cr = std::cos(roll), sr = std::sin(roll);
    p = {p.x * cr - p.y * sr, p.x * sr + p.y * cr, p.z};
    double cp = std::cos(pitch), sp = std::sin(pitch);
    p = {p.x, p.y * cp + p.z * sp, -p.y * sp + p.z * cp};
    double cy = std::cos(yaw), sy = std::sin(yaw);
    p = {p.x * cy + p.z * sy, p.y, -p.x * sy + p.z * cy};
    return p + pos;
  }
};

struct Scene {
  std::vector<Tri> tris;
  Col sky = C::sky;
  double fog = 450;  // metres until things fade halfway into the sky colour (0 = off)
  bool glow = false;  // set true before adding shapes that should glow, then back to false

  void quad(V3 a, V3 b, V3 c, V3 d, Col col) {
    tris.push_back({a, b, c, col, glow});
    tris.push_back({a, c, d, col, glow});
  }
  // Box: size (w along X, h along Y, d along Z), local origin at bottom centre.
  void box(Pose p, V3 size, Col col) {
    double w = size.x / 2, h = size.y, d = size.z / 2;
    V3 v[8] = {{-w, 0, -d}, {w, 0, -d}, {w, h, -d}, {-w, h, -d},
               {-w, 0, d},  {w, 0, d},  {w, h, d},  {-w, h, d}};
    for (auto& q : v) q = p.apply(q);
    quad(v[0], v[1], v[2], v[3], col);  // back
    quad(v[5], v[4], v[7], v[6], col);  // front
    quad(v[4], v[0], v[3], v[7], col);  // left
    quad(v[1], v[5], v[6], v[2], col);  // right
    quad(v[3], v[2], v[6], v[7], col);  // top
    quad(v[4], v[5], v[1], v[0], col);  // bottom
  }
  void box(V3 bottomCentre, V3 size, Col col, double yaw = 0) {
    Pose p; p.pos = bottomCentre; p.yaw = yaw; box(p, size, col);
  }
  // Cylinder standing on its bottom centre.
  void cylinder(Pose p, double r, double h, Col col, int seg = 20) {
    for (int i = 0; i < seg; i++) {
      double a0 = 2 * PI * i / seg, a1 = 2 * PI * (i + 1) / seg;
      V3 b0 = p.apply({r * std::cos(a0), 0, r * std::sin(a0)}), b1 = p.apply({r * std::cos(a1), 0, r * std::sin(a1)});
      V3 t0 = p.apply({r * std::cos(a0), h, r * std::sin(a0)}), t1 = p.apply({r * std::cos(a1), h, r * std::sin(a1)});
      quad(b0, b1, t1, t0, col);
      tris.push_back({p.apply({0, h, 0}), t0, t1, col, glow});
      tris.push_back({p.apply({0, 0, 0}), b1, b0, col, glow});
    }
  }
  void cylinder(V3 bottomCentre, double r, double h, Col col) { Pose p; p.pos = bottomCentre; cylinder(p, r, h, col); }
  void sphere(V3 c, double r, Col col, int seg = 16) { ellipsoid(c, V3(r, r, r), col, seg); }
  // A person for the previz you send to a video model: one tilted cylinder from the feet to the top of the head,
  // no arms or legs. Lean it to run, shorten it to crouch or roll, lay it down to slide, lift it to jump.
  // Articulated bodies make the model copy their stiff poses; a capsule only says where and when.
  void capsule(V3 feet, V3 top, Col col, double r = 0.24) {
    V3 v = top - feet; double L = len(v), hz = std::sqrt(v.x * v.x + v.z * v.z);
    Pose p; p.pos = feet; p.yaw = std::atan2(v.x, v.z); p.pitch = -std::atan2(hz, v.y);
    cylinder(p, r, std::max(L, 0.45), col, 16);
  }
  // Stretched sphere: radii along X, Y, Z. Good for dunes, rocks, bodies, domes (half buried).
  void ellipsoid(V3 c, V3 r, Col col, int seg = 16) {
    for (int i = 0; i < seg / 2; i++)
      for (int j = 0; j < seg; j++) {
        auto P = [&](int a, int b) {
          double th = PI * a / (seg / 2), ph = 2 * PI * b / seg;
          return c + V3(r.x * std::sin(th) * std::cos(ph), r.y * std::cos(th), r.z * std::sin(th) * std::sin(ph));
        };
        quad(P(i, j), P(i, j + 1), P(i + 1, j + 1), P(i + 1, j), col);
      }
  }
  // A simple person (about 1.75 m) facing +Z when yaw = 0. Origin = between the feet.
  //   stride: swing legs/arms for walking (radians, e.g. 0.4*sin(t*7))
  //   crouch: 0 = standing, 1 = deep crouch (knees bend forward, hips drop)
  //   head:   colour of the head (a helmet, hair…); a dark visor marks where the face looks
  void person(Pose p, Col body, double height = 1.75, double stride = 0, double crouch = 0, Col head = C::skin) {
    double s = height / 1.75, c = clamp01(crouch);
    const double shin = 0.42, thigh = 0.43;
    double hipY = (shin + thigh) * (1 - 0.42 * c);
    double th = std::acos(std::max(-1.0, std::min(1.0, (hipY - shin) / thigh)));  // thigh tilt
    double kz = thigh * std::sin(th);
    for (int side = -1; side <= 1; side += 2) {
      double sw = side * stride * (1 - c);
      Pose hip{p.apply(V3(side * 0.11, hipY, 0) * s), p.yaw, p.pitch + sw, p.roll};
      Pose knee{hip.apply(V3(0, -thigh * std::cos(th), kz) * s), p.yaw, p.pitch + sw, p.roll};
      box(Pose{knee.pos, p.yaw, p.pitch + sw + th, p.roll}, V3(0.16, thigh, 0.18) * s, body);  // thigh up to hip
      box(Pose{knee.pos, p.yaw, p.pitch + sw + PI, p.roll}, V3(0.15, shin, 0.17) * s, body);         // shin down to foot
    }
    Pose torso{p.apply(V3(0, hipY, 0) * s), p.yaw, p.pitch - 0.35 * c, p.roll};  // leans forward when crouching
    box(torso, V3(0.44, 0.62, 0.26) * s, body);
    for (int side = -1; side <= 1; side += 2)
      box(Pose{torso.apply(V3(side * 0.30, 0.60, 0) * s), p.yaw, torso.pitch - side * stride * (1 - c) + PI, p.roll + side * 0.08},
          V3(0.13, 0.62, 0.14) * s, body);
    V3 hc = torso.apply(V3(0, 0.76, 0) * s);
    sphere(hc, 0.14 * s, head, 12);
    box(Pose{torso.apply(V3(0, 0.74, 0.11) * s), p.yaw, torso.pitch, p.roll}, V3(0.18, 0.07, 0.06) * s, C::black);  // visor / eyes
  }
  // Flat ground rectangle at height y.
  void ground(double x0, double z0, double x1, double z1, double y, Col col) {
    quad({x0, y, z0}, {x1, y, z0}, {x1, y, z1}, {x0, y, z1}, col);
  }
};

// ---------- camera & shots ----------
struct Camera {
  V3 pos, target;
  double lens = 35;  // mm on a full-frame (36 mm wide) sensor: 24 wide, 35 normal, 50-85 tight
};
inline Camera cam(V3 pos, V3 target, double lens) { Camera c; c.pos = pos; c.target = target; c.lens = lens; return c; }

struct Shot {
  int start, end;  // frames, end exclusive. Shots must touch: next.start == this.end
  std::string note;
  // t = film time in seconds, u = 0..1 progress inside this shot
  std::function<Camera(double t, double u)> camera;
};

struct Film {
  std::string name = "film";
  int width = 1920, height = 1080, fps = 24;
  std::function<void(Scene&, double t)> build;  // place every shape for time t
  std::vector<Shot> shots;
};

// ---------- rasterizer ----------
struct Image {
  int w, h;
  std::vector<unsigned char> rgb;
  std::vector<float> depth;  // stores 1/z (bigger = closer)
  Image(int W, int H) : w(W), h(H), rgb(W * H * 3), depth(W * H) {}
};

inline void render(const Scene& sc, const Camera& cm, Image& img) {
  for (int i = 0; i < img.w * img.h; i++) {
    img.rgb[i * 3] = (unsigned char)(sc.sky.r * 255);
    img.rgb[i * 3 + 1] = (unsigned char)(sc.sky.g * 255);
    img.rgb[i * 3 + 2] = (unsigned char)(sc.sky.b * 255);
    img.depth[i] = 0;
  }
  V3 fwd = norm(cm.target - cm.pos);
  V3 right = norm(cross(fwd, V3(0, 1, 0)));
  if (len(right) < 1e-6) right = V3(1, 0, 0);
  V3 up = cross(right, fwd);
  double f = cm.lens / 36.0 * img.w;  // focal length in pixels
  const double nearZ = 0.05;
  V3 light = norm(V3(-0.45, 0.85, -0.35));

  auto toView = [&](V3 p) { V3 d = p - cm.pos; return V3(dot(d, right), dot(d, up), dot(d, fwd)); };

  for (const Tri& t : sc.tris) {
    V3 n = norm(cross(t.b - t.a, t.c - t.a));
    V3 centre = (t.a + t.b + t.c) * (1.0 / 3);
    if (dot(n, cm.pos - centre) < 0) n = n * -1;  // face the camera: no winding rules needed
    double shade = t.glow ? 1.0 : 0.42 + 0.58 * std::max(0.0, dot(n, light));
    double dist = len(centre - cm.pos);
    double fogk = sc.fog > 0 ? 1 - std::pow(0.5, dist / sc.fog) : 0;
    Col c{lerp(t.col.r * shade, sc.sky.r, fogk), lerp(t.col.g * shade, sc.sky.g, fogk), lerp(t.col.b * shade, sc.sky.b, fogk)};
    unsigned char R = (unsigned char)(std::min(1.0, c.r) * 255), G = (unsigned char)(std::min(1.0, c.g) * 255),
                  B = (unsigned char)(std::min(1.0, c.b) * 255);

    // clip against the near plane (Sutherland-Hodgman)
    V3 in[3] = {toView(t.a), toView(t.b), toView(t.c)};
    V3 poly[4]; int pn = 0;
    for (int i = 0; i < 3; i++) {
      V3 A = in[i], Bv = in[(i + 1) % 3];
      bool ain = A.z >= nearZ, bin = Bv.z >= nearZ;
      if (ain) poly[pn++] = A;
      if (ain != bin) { double k = (nearZ - A.z) / (Bv.z - A.z); poly[pn++] = lerp(A, Bv, k); }
    }
    if (pn < 3) continue;
    for (int k = 1; k + 1 < pn; k++) {
      V3 vv[3] = {poly[0], poly[k], poly[k + 1]};
      double sx[3], sy[3], iz[3];
      for (int i = 0; i < 3; i++) {
        iz[i] = 1.0 / vv[i].z;
        sx[i] = img.w * 0.5 + f * vv[i].x * iz[i];
        sy[i] = img.h * 0.5 - f * vv[i].y * iz[i];
      }
      double area = (sx[1] - sx[0]) * (sy[2] - sy[0]) - (sx[2] - sx[0]) * (sy[1] - sy[0]);
      if (std::fabs(area) < 1e-9) continue;
      int x0 = std::max(0, (int)std::floor(std::min({sx[0], sx[1], sx[2]})));
      int x1 = std::min(img.w - 1, (int)std::ceil(std::max({sx[0], sx[1], sx[2]})));
      int y0 = std::max(0, (int)std::floor(std::min({sy[0], sy[1], sy[2]})));
      int y1 = std::min(img.h - 1, (int)std::ceil(std::max({sy[0], sy[1], sy[2]})));
      for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
          double px = x + 0.5, py = y + 0.5;
          double w0 = ((sx[1] - px) * (sy[2] - py) - (sx[2] - px) * (sy[1] - py)) / area;
          double w1 = ((sx[2] - px) * (sy[0] - py) - (sx[0] - px) * (sy[2] - py)) / area;
          double w2 = 1 - w0 - w1;
          if (w0 < 0 || w1 < 0 || w2 < 0) continue;
          float z = (float)(w0 * iz[0] + w1 * iz[1] + w2 * iz[2]);
          int idx = y * img.w + x;
          if (z <= img.depth[idx]) continue;
          img.depth[idx] = z;
          img.rgb[idx * 3] = R; img.rgb[idx * 3 + 1] = G; img.rgb[idx * 3 + 2] = B;
        }
    }
  }
}

// ---------- output ----------
inline int shotAt(const Film& film, int frame) {
  for (size_t i = 0; i < film.shots.size(); i++)
    if (frame >= film.shots[i].start && frame < film.shots[i].end) return (int)i;
  return -1;
}

inline void renderFrame(const Film& film, int frame, Image& img) {
  int s = shotAt(film, frame);
  const Shot& sh = film.shots[s];
  double t = (double)frame / film.fps;
  double u = sh.end - sh.start > 1 ? (double)(frame - sh.start) / (sh.end - sh.start - 1) : 0;
  Scene sc;
  film.build(sc, t);
  render(sc, sh.camera(t, u), img);
}

inline bool writeVideo(const Film& film, int f0, int f1, int W, int H, const std::string& out) {
  char cmd[1024];
  std::snprintf(cmd, sizeof cmd,
                "ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgb24 -s %dx%d -r %d -i - "
                "-c:v libx264 -preset medium -crf 18 -pix_fmt yuv420p -an \"%s\"",
                W, H, film.fps, out.c_str());
  FILE* p = GB_POPEN(cmd, GB_WMODE);
  if (!p) { std::fprintf(stderr, "Could not start FFmpeg. Is it installed and on the PATH?\n"); return false; }
  Image img(W, H);
  for (int fr = f0; fr < f1; fr++) {
    renderFrame(film, fr, img);
    std::fwrite(img.rgb.data(), 1, img.rgb.size(), p);
    if ((fr - f0) % film.fps == 0) std::fprintf(stderr, "\r  frame %d / %d", fr - f0, f1 - f0);
  }
  std::fprintf(stderr, "\r  frame %d / %d\n", f1 - f0, f1 - f0);
  return GB_PCLOSE(p) == 0;
}

inline bool writePNG(const Image& img, const std::string& out) {
  char cmd[1024];
  std::snprintf(cmd, sizeof cmd,
                "ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgb24 -s %dx%d -i - -frames:v 1 \"%s\"", img.w, img.h,
                out.c_str());
  FILE* p = GB_POPEN(cmd, GB_WMODE);
  if (!p) return false;
  std::fwrite(img.rgb.data(), 1, img.rgb.size(), p);
  return GB_PCLOSE(p) == 0;
}

// Contact sheet: one row per shot, columns = first frame, middle, last frame.
// The last frame of row N and the first of row N+1 are the two sides of a cut.
inline bool writeSheet(const Film& film, const std::string& out) {
  const int tw = 480, th = 270, pad = 6;
  int rows = (int)film.shots.size();
  Image sheet(3 * tw + 4 * pad, rows * th + (rows + 1) * pad);
  std::fill(sheet.rgb.begin(), sheet.rgb.end(), 20);
  Image img(tw, th);
  for (int r = 0; r < rows; r++) {
    const Shot& s = film.shots[r];
    int frames[3] = {s.start, (s.start + s.end - 1) / 2, s.end - 1};
    for (int c = 0; c < 3; c++) {
      renderFrame(film, frames[c], img);
      int ox = pad + c * (tw + pad), oy = pad + r * (th + pad);
      for (int y = 0; y < th; y++)
        std::memcpy(&sheet.rgb[((oy + y) * sheet.w + ox) * 3], &img.rgb[y * tw * 3], tw * 3);
    }
  }
  return writePNG(sheet, out);
}

inline int totalFrames(const Film& film) { return film.shots.empty() ? 0 : film.shots.back().end; }

// Checks the shot list: shots touch with no gap or overlap, every shot has a camera.
inline bool checkShots(const Film& film) {
  bool ok = true;
  int expect = 0;
  for (size_t i = 0; i < film.shots.size(); i++) {
    const Shot& s = film.shots[i];
    if (s.start != expect) { std::fprintf(stderr, "Shot %zu starts at frame %d, expected %d\n", i + 1, s.start, expect); ok = false; }
    if (s.end <= s.start) { std::fprintf(stderr, "Shot %zu has no frames\n", i + 1); ok = false; }
    if (!s.camera) { std::fprintf(stderr, "Shot %zu has no camera\n", i + 1); ok = false; }
    expect = s.end;
  }
  return ok;
}

inline void printTable(const Film& film) {
  std::printf("%-5s %-12s %-14s %-8s %s\n", "Shot", "Frames", "Seconds", "Length", "Note");
  for (size_t i = 0; i < film.shots.size(); i++) {
    const Shot& s = film.shots[i];
    std::printf("%-5zu %4d-%-7d %5.2f-%-8.2f %5.2fs  %s\n", i + 1, s.start, s.end - 1, (double)s.start / film.fps,
                (double)s.end / film.fps, (double)(s.end - s.start) / film.fps, s.note.c_str());
  }
  std::printf("Total: %d frames = %.2f s at %d fps\n", totalFrames(film), (double)totalFrames(film) / film.fps, film.fps);
}

// Command line:
//   film                  render the whole film, 1080p, silent MP4, hard cuts
//   film --shot 4         render only shot 4
//   film --preview        half resolution (fast)
//   film --sheet          contact sheet PNG: start, middle and end of every shot
//   film --table          print the shot table and check that the shots add up
//   film --still 120      one PNG of frame 120
//   film --out path.mp4   output path (default out/<name>.mp4)
inline int run(Film& film, int argc, char** argv) {
  int shot = -1, still = -1;
  bool preview = false, sheet = false, table = false;
  std::string out;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    if (a == "--shot" && i + 1 < argc) shot = std::atoi(argv[++i]);
    else if (a == "--still" && i + 1 < argc) still = std::atoi(argv[++i]);
    else if (a == "--preview") preview = true;
    else if (a == "--sheet") sheet = true;
    else if (a == "--table") table = true;
    else if (a == "--out" && i + 1 < argc) out = argv[++i];
    else { std::fprintf(stderr, "Unknown option %s\n", a.c_str()); return 2; }
  }
  if (!checkShots(film)) return 1;
  if (table) { printTable(film); return 0; }
  int W = preview ? film.width / 2 : film.width, H = preview ? film.height / 2 : film.height;
  std::system(
#ifdef _WIN32
      "if not exist out mkdir out"
#else
      "mkdir -p out build"
#endif
  );
  if (sheet) {
    if (out.empty()) out = "out/" + film.name + "_sheet.png";
    std::printf("Contact sheet -> %s\n", out.c_str());
    return writeSheet(film, out) ? 0 : 1;
  }
  if (still >= 0) {
    if (out.empty()) out = "out/" + film.name + "_frame" + std::to_string(still) + ".png";
    Image img(W, H);
    renderFrame(film, still, img);
    return writePNG(img, out) ? 0 : 1;
  }
  int f0 = 0, f1 = totalFrames(film);
  if (shot > 0) {
    if (shot > (int)film.shots.size()) { std::fprintf(stderr, "There is no shot %d\n", shot); return 2; }
    f0 = film.shots[shot - 1].start; f1 = film.shots[shot - 1].end;
    if (out.empty()) out = "out/" + film.name + "_shot" + std::to_string(shot) + ".mp4";
  }
  if (out.empty()) out = "out/" + film.name + (preview ? "_preview" : "") + ".mp4";
  std::printf("Rendering %s: frames %d-%d at %dx%d -> %s\n", film.name.c_str(), f0, f1 - 1, W, H, out.c_str());
  std::fflush(stdout);
  return writeVideo(film, f0, f1, W, H, out) ? 0 : 1;
}

}  // namespace gb
