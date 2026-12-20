// films/chase/film.cpp — 25-second example: a red car escapes a black SUV through the city
// and jumps a rising drawbridge. 9 shots, 24 fps, 600 frames.
//
// Colours (say this in the video-model prompt):
//   red box = the hero car · black box = the SUV chasing it · yellow = delivery truck
//   steel blue = the drawbridge and its towers · light grey = buildings · dark grey = road
//   blue = river water · white = lane lines · green = pedestrian on the corner
//
// Build:  c++ -std=c++17 -O2 -I engine films/chase/film.cpp -o build/chase
// Render: ./build/chase            (full film)   ./build/chase --shot 8   (one shot)
#include "greybox.h"
using namespace gb;

// ---------- the action (all in seconds and metres) ----------
const double ROAD_X = 1.8;               // both cars use the right lane
const double CROSS_Z = 250;              // cross street
const double HINGE_A = 440, HINGE_B = 520, LEAF = 38;  // drawbridge
const double G = 9.81;

double leafAngle(double t) {  // both bridge leaves rise together
  return deg(22) * ease(t, 13.5, 17.0) + deg(18) * ease(t, 22.0, 25.0);
}

// Hero car: drives 25 m/s, climbs leaf A, flies over the gap, lands on the far road.
const double T_RAMP = HINGE_A / 25.0;              // 17.6 s reaches the hinge
const double T_TIP = T_RAMP + LEAF / 25.0;         // 19.12 s leaves the tip
struct State { V3 pos; double pitch; };
State hero(double t) {
  double a = deg(22);
  if (t < T_RAMP) return {{ROAD_X, 0, 25 * t}, 0};
  if (t < T_TIP) {
    double s = 25 * (t - T_RAMP);
    return {{ROAD_X, s * std::sin(a), HINGE_A + s * std::cos(a)}, a};
  }
  double vz = 25 * std::cos(a), vy = 25 * std::sin(a);
  double z0 = HINGE_A + LEAF * std::cos(a), y0 = LEAF * std::sin(a);
  double tl = (vy + std::sqrt(vy * vy + 2 * G * y0)) / G;  // flight time to the road
  double dt = t - T_TIP;
  if (dt < tl) {
    double vyy = vy - G * dt;
    return {{ROAD_X, y0 + vy * dt - 0.5 * G * dt * dt, z0 + vz * dt}, std::atan2(vyy, vz) * 0.8};
  }
  double zl = z0 + vz * tl;
  double bounce = 0.25 * std::exp(-6 * (dt - tl)) * std::fabs(std::sin(14 * (dt - tl)));
  return {{ROAD_X, bounce, zl + 23 * (dt - tl)}, 0};
}

// SUV: 20 m behind, brakes for the truck, waits, chases again, stops at the bridge.
double suvZ(double t) {
  if (t < 10.0) return 25 * t - 20;                                   // 230 m at 10 s
  if (t < 10.8) { double d = t - 10.0; return 230 + 25 * d - 0.5 * 31.25 * d * d; }  // stops at 240
  if (t < 12.2) return 240;
  if (t < 14.7) { double d = t - 12.2; return 240 + 5 * d * d; }      // speeds up to 25 m/s
  double z = 271.25 + 25 * (t - 14.7);
  if (z < 400) return z;
  double t0 = 14.7 + (400 - 271.25) / 25, d = std::min(t - t0, 25.0 / 9.77);
  return 400 + 25 * d - 0.5 * 9.77 * d * d;                           // stops near 432 m
}

double truckX(double t) { return -8 + 10 * (t - 10.1); }  // crosses the road left to right

// ---------- shapes ----------
void car(Scene& s, State st, Col col) {
  Pose p; p.pos = st.pos; p.pitch = st.pitch;   // positive pitch = nose up
  s.box(p, {1.9, 0.75, 4.4}, col);
  Pose cab = p; cab.pos = p.apply({0, 0.75, -0.3});
  s.box(cab, {1.7, 0.55, 2.2}, col);
}
void suv(Scene& s, double z) {
  Pose p; p.pos = {ROAD_X, 0, z};
  s.box(p, {2.1, 1.1, 4.9}, C::black);
  Pose cab = p; cab.pos = p.apply({0, 1.1, -0.4});
  s.box(cab, {2.0, 0.7, 3.4}, C::black);
}
void truck(Scene& s, double x) {
  s.box({x + 4.8, 0, CROSS_Z}, {2.4, 3.0, 2.5}, C::yellow);  // cab in front (moving +X)
  s.box({x - 1.2, 0, CROSS_Z}, {9.0, 3.8, 2.6}, C::yellow);  // trailer
}

double hash(int i) { unsigned x = i * 2654435761u; x ^= x >> 13; x *= 0x5bd1e995; x ^= x >> 15; return (x % 1000) / 1000.0; }

void city(Scene& s) {
  s.ground(-400, -200, 400, 430, -0.01, C::ground);
  s.ground(-400, 530, 400, 1200, -0.01, C::ground);
  s.ground(-6, -200, 6, 430, 0, C::road);
  s.ground(-6, 530, 6, 1200, 0, C::road);
  s.ground(-400, CROSS_Z - 6, 400, CROSS_Z + 6, 0, C::road);   // cross street
  s.ground(-400, 430, 400, 530, -6, C::water);                  // river
  for (double z = -200; z < 1200; z += 12)                      // lane dashes
    if ((z < 430 || z > 530) && std::fabs(z - CROSS_Z) > 8) s.box({0, 0, z}, {0.18, 0.02, 4}, C::white);
  // buildings on both sides, with a gap for the cross street and the river
  int k = 0;
  for (double z = -180; z < 420; z += 22, k++)
    for (int side = -1; side <= 1; side += 2) {
      if (std::fabs(z - CROSS_Z) < 20) continue;
      double h = 12 + 40 * hash(k * 2 + (side > 0));
      double w = 14 + 6 * hash(k * 7 + 3), d = 16 + 4 * hash(k * 5 + 1);
      s.box({side * (13 + w / 2), 0, z}, {w, h, d}, C::building);
    }
  for (double z = 560; z < 1150; z += 26, k++)
    for (int side = -1; side <= 1; side += 2)
      s.box({side * (16 + 6 * hash(k)), 0, z}, {18, 8 + 25 * hash(k * 3 + side), 18}, C::building);
}

void bridge(Scene& s, double t) {
  double a = leafAngle(t);
  auto leaf = [&](double hz, double dir) {
    Pose p; p.pos = {0, -0.6, hz}; p.pitch = dir > 0 ? a : -a;  // the free ends rise
    // a box whose back edge sits on the hinge: shift it half a leaf along its own length
    Pose q = p; q.pos = p.apply({0, 0, dir * LEAF / 2});
    s.box(q, {12, 0.6, LEAF}, C::steel);
  };
  leaf(HINGE_A, +1);
  leaf(HINGE_B, -1);
  for (double hz : {HINGE_A, HINGE_B})                         // towers
    for (int side = -1; side <= 1; side += 2) s.box({side * 8.0, -6, hz}, {2.5, 24, 4}, C::steel);
  s.box({0, -6, HINGE_A - 4}, {16, 6, 8}, C::steel);           // piers
  s.box({0, -6, HINGE_B + 4}, {16, 6, 8}, C::steel);
}

void scene(Scene& s, double t) {
  city(s);
  bridge(s, t);
  car(s, hero(t), C::red);
  suv(s, suvZ(t));
  double tx = truckX(t);
  if (tx > -60 && tx < 60) truck(s, tx);
  Pose walker; walker.pos = {-8.5 - 1.2 * ease(t, 9.6, 10.3), 0, CROSS_Z - 8}; walker.yaw = deg(90);
  s.person(walker, C::green);                                  // pedestrian on the corner steps back
}

// ---------- the shots ----------
int main(int argc, char** argv) {
  Film film;
  film.name = "chase";
  film.build = scene;
  auto H = [](double t) { return hero(t).pos; };
  film.shots = {
      {0, 72, "Aerial push: the red car races down the avenue, the SUV behind it", [&](double t, double u) {
         V3 h = H(t);
         return cam({h.x - 3, lerp(40, 26, u), h.z - lerp(45, 34, u)}, h + V3(0, 0, -5), 28);
       }},
      {72, 132, "Side tracking, low: the red car fills the frame, buildings stream past", [&](double t, double u) {
         V3 h = H(t);
         return cam({h.x - 8.5, 1.0, h.z + lerp(3, -1, u)}, h + V3(0, 0.8, 0), 35);
       }},
      {132, 192, "Behind the SUV: the red car is just ahead", [&](double t, double u) {
         double z = suvZ(t);
         return cam({ROAD_X + 1.6, 2.6, z - 11}, H(t) + V3(0, 1, 0), 50);
       }},
      {192, 264, "Intersection, static wide: the truck pulls out, the red car slips past its nose", [&](double t, double u) {
         return cam({-15, 2.2, CROSS_Z - 16}, {0, 1.3, CROSS_Z + 2}, 24);
       }},
      {264, 318, "SUV brakes hard, the truck blocks the road in front of it", [&](double t, double u) {
         double z = suvZ(t);
         return cam({ROAD_X + 4.8, 1.3, z - 5}, {-1, 1.8, CROSS_Z}, 35);
       }},
      {318, 390, "Riverbank wide: the drawbridge starts to rise, the red car is coming", [&](double t, double u) {
         return cam({-48, lerp(10, 13, u), 486}, {0, 4, lerp(445, 452, u)}, 28);
       }},
      {390, 462, "Chase cam behind the red car: it climbs the rising leaf", [&](double t, double u) {
         V3 h = H(std::min(t, T_TIP - 0.05));
         double a = deg(22);
         double cz = std::min(h.z - 16, HINGE_A + (LEAF - 18) * std::cos(a));
         double cy = cz > HINGE_A ? (cz - HINGE_A) * std::tan(a) + 3.2 : 3.2;
         return cam({ROAD_X - 1.5, cy, cz}, H(t) + V3(0, 0.5, 6), 35);
       }},
      {462, 540, "Side profile, wide: the jump over the gap", [&](double t, double u) {
         V3 h = H(t);
         return cam({-40, 7, 505}, {0, lerp(h.y, 6, 0.5), lerp(h.z, 505, 0.35)}, 40);
       }},
      {540, 600, "Behind the stopped SUV, crane up: the red car drives away on the far side", [&](double t, double u) {
         double z = suvZ(t);
         double e = ease(u, 0, 1);
         return cam({ROAD_X + 0.6, lerp(2.8, 8, e), z - lerp(9, 15, e)}, {ROAD_X, lerp(1.5, 0, e), lerp(z + 10, 450, e)}, 35);
       }},
  };
  return run(film, argc, argv);
}
