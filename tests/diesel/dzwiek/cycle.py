import numpy as np, scipy.io.wavfile as w, scipy.signal as sg
def load(n):
    sr,x=w.read(n+'.wav'); return sr,x.astype(float)/32768
def sync_score(x,sr,fr):
    T=2.0/fr; N=int(len(x)/(T*sr))
    if N<3: return 0,None
    L=int(T*sr*64)//64
    # resample cycles to fixed L by phase
    t=np.arange(N*L)/L*T
    cyc=np.interp(t,np.arange(len(x))/sr,x).reshape(N,L)
    avg=cyc.mean(0)
    return (avg**2).mean()/((cyc**2).mean()), cyc
if __name__=="__main__":
  for n,lo,hi in [('697_st43-idle-1',5.5,6.2),('697_st43-idle-2',7.9,8.6),('697_st43-idle-3',9.5,10.3),('697_st43-idle-4',11.6,12.7)]:
     sr,x=load(n)
     fs=np.arange(lo,hi,0.0005)
     sc=[sync_score(x,sr,f)[0] for f in fs]
     i=int(np.argmax(sc)); fr=fs[i]
     s,cyc=sync_score(x,sr,fr)
     # cycle-to-cycle correlation
     cc=[np.corrcoef(cyc[k],cyc[k+1])[0,1] for k in range(len(cyc)-1)]
     print(f"{n}: {fr*60:.1f} rpm, cycles {len(cyc)}, periodic share {s:.2f}, cycle corr mean {np.mean(cc):.2f} min {np.min(cc):.2f}")
