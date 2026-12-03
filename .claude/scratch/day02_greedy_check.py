import itertools, random
W="roygbv"; REV="rvbgyo"
def dist(s):
    pos=0
    for c in s:
        while True:
            pos+=1
            if W[pos%6]==c: break
    return pos
def greedy(s):
    counts={}
    for c in s: counts[c]=counts.get(c,0)+1
    out=""; steps=0
    while counts:
        w=REV[steps%6]
        if w in counts:
            counts[w]-=1; out+=w
            if counts[w]==0: del counts[w]
        else: steps+=1
    return out
random.seed(1); worse=0; trials=0
for n in range(1,8):
    for _ in range(300):
        s="".join(random.choice(W) for _ in range(n))
        best=max(dist("".join(p)) for p in set(itertools.permutations(s)))
        trials+=1
        if dist(greedy(s))!=best:
            worse+=1
            if worse<=5: print("MISS",s,dist(greedy(s)),best)
print("trials",trials,"misses",worse)
print("control obbvb", dist("obbvb"), dist(greedy("obbvb")))
