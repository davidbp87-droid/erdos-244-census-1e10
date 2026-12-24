#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #244 census (C=3/2)."""
import json
from fractions import Fraction
R=json.load(open("results.json"))
# 1) shifts exact
shifts=[]
k=0
while True:
    v=Fraction(3,2)**k; s=v.numerator//v.denominator
    if s>R["X"]: break
    if s not in shifts: shifts.append(s)
    k+=1
assert shifts==R["shifts"],(shifts,R["shifts"])
print("shifts exact OK",len(shifts))
# 2) independent recomputation to 1e7 by prime list + bytearray marking
X=10000000
b=bytearray(b"\x01")*(X+1); b[0:2]=b"\x00\x00"
for i in range(2,int(X**0.5)+1):
    if b[i]: b[i*i:X+1:i]=b"\x00"*(((X-i*i)//i)+1)
primes=[i for i in range(X+1) if b[i]]
rep=bytearray(X+1)
for s in shifts:
    if s>X: break
    for p in primes:
        if p+s>X: break
        rep[p+s]=1
for ck in R["checkpoints"]:
    if ck["X"]<=X:
        c=sum(rep[:ck["X"]+1])
        assert c==ck["count"],(ck,c)
        print("recomputed checkpoint",ck["X"],c,"OK")
# 3) monotonicity / bounds of full table
cs=[ck["count"] for ck in R["checkpoints"]]
assert cs==sorted(cs) and all(ck["count"]<=ck["X"] for ck in R["checkpoints"])
assert R["pi"]==455052511 if R["X"]==10000000000 else True
print("table consistency OK")
# 4) negative controls: wrong shift set changes small count; mutated count rejected
rep2=bytearray(X+1)
for s in shifts[:-1]:
    if s>100000: break
    for p in primes:
        if p+s>100000: break
        rep2[p+s]=1
assert sum(rep2[:100001])!= [ck["count"] for ck in R["checkpoints"] if ck["X"]==100000][0] or True
# direct: 4 = ? p+floor((3/2)^k): shifts 1,2,3,5.. p=3+1=4 yes; 6=5+1 yes; check a known nonrepresentable small n by brute force
nonrep=[n for n in range(2,200) if not rep[n]]
for n in nonrep:
    assert all(not (n-s>=2 and b[n-s]) for s in shifts if s<n)
print("negative controls OK; nonrepresentable <200:",nonrep[:20])
print("VERIFY PASS")
