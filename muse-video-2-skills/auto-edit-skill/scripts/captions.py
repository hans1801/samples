"""Build ASS captions from a reviewed word list without network access."""
import json, math, re, sys
from pathlib import Path

def norm(t):
    return re.sub(r"[^\w]", "", t.casefold())

def ts(sec):
    total = round(sec * 100)
    h, rest = divmod(total, 360000)
    m, rest = divmod(rest, 6000)
    return f"{h}:{m:02d}:{rest//100:02d}.{rest%100:02d}"

def build(words, script, target):
    if target not in (2,3,4) or not words or len(script) != len(words):
        raise ValueError("Check word count and target group size.")
    for i,(w,token) in enumerate(zip(words,script)):
        if not norm(token) or norm(w["w"]) != norm(token) or re.search(r"[{}\\]",token):
            raise ValueError(f"Review script and audio at word {i+1}.")
        if not (0 <= w["s"] < w["e"] and math.isfinite(w["e"])) or (i and words[i-1]["e"] > w["s"]):
            raise ValueError(f"Review timestamps at word {i+1}.")
    n=len(words)
    best={n:(0,None)}
    for i in range(n-1,-1,-1):
        for size in (target,2,3,4):
            j=i+size
            if j not in best:
                continue
            start=words[i]["s"]
            end=words[j-1]["e"]
            limit=words[j]["s"] if j<n else end
            if round(limit*100)-round(start*100)<40:
                continue
            if len(" ".join(script[i:j]))>20:
                continue
            end=min(limit,max(end,start+0.4))
            cost=best[j][0]+0.1+abs(target-size)+sum(6 for k in range(i,j-1) if re.search(r"[.!?]$",script[k]) or words[k+1]["s"]-words[k]["e"]>0.45)
            if i not in best or cost<best[i][0]:
                best[i]=(cost,(j,start,end))
    if 0 not in best:
        raise ValueError("No valid grouping. Review phrase boundaries manually.")
    groups=[]
    i=0
    while i<n:
        j,start,end=best[i][1]
        groups.append((start,end,script[i:j]))
        i=j
    return groups

HEAD="""[Script Info]
ScriptType: v4.00+
PlayResX: 1080
PlayResY: 1920

[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding
Style: Cap,Montserrat,84,&H00FFFFFF,&H00FFFFFF,&H00000000,&H00000000,1,0,0,0,100,100,0,0,1,6,0,2,80,80,520,1

[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
"""
if __name__=="__main__":
    if len(sys.argv) not in (4,5,6):
        raise SystemExit("captions.py words.json script.txt output.ass [emphasis_csv] [target]")
    words=json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
    script=Path(sys.argv[2]).read_text(encoding="utf-8").split()
    emph={norm(e) for e in sys.argv[4].split(",")} if len(sys.argv)>4 else set()
    groups=build(words,script,int(sys.argv[5]) if len(sys.argv)>5 else 3)
    with open(sys.argv[3],"x",encoding="utf-8") as out:
        out.write(HEAD)
        for start,end,tokens in groups:
            s=" ".join(r"{\c&H0000D4FF&}"+t+r"{\c&H00FFFFFF&}" if norm(t) in emph else t for t in tokens)
            out.write(f"Dialogue: 0,{ts(start)},{ts(end)},Cap,,0,0,0,,{s}\n")
    print("Words per group:",[len(g[2]) for g in groups])
