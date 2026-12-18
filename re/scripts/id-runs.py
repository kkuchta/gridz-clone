import json,sys,re
rows=[json.loads(l) for l in open(sys.argv[1])]
lo,hi=int(sys.argv[2]),int(sys.argv[3])
c=[r for r in rows if r.get("hook")=="GDCObjectCtor" and lo<=r["id"]<=hi]
def key(r):
    s=[r.get(k,"") for k in ("caller","caller2","caller3")]
    names=[x.split()[1].split("__")[0] if len(x.split())>1 else "" for x in s]
    # pick the most "game-level" name: the deepest
    for n in reversed(names):
        if n and n not in ("ct","MakeObject","MakeSprite","NewAnimWorld","Make","CreateStateCollection","AddStateResources"): return n
    return names[-1]
runs=[]
for r in c:
    k=key(r)
    if runs and runs[-1][0]==k: runs[-1][2]+=1
    else: runs.append([k,r["id"],1])
for k,i,n in runs: print(f"{i:6} {n:4} {k}")
