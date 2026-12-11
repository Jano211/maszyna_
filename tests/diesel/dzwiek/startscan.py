import numpy as np, scipy.signal as sg, sys
from cycle import load
def scan(n, step=0.5, W=1.0):
    sr,x=load(n)
    sos=sg.butter(2,[25,400],'band',fs=sr,output='sos'); y=sg.sosfiltfilt(sos,x)
    env=np.abs(sg.hilbert(y)); env=sg.sosfiltfilt(sg.butter(2,50,fs=sr,output='sos'),env)
    d=max(1,sr//2205); e=env[::d]; fs=sr/d; w=int(W*fs)
    rows=[]
    for k in range(0,len(e)-w,int(step*fs)):
        s=e[k:k+w]-e[k:k+w].mean(); ac=np.correlate(s,s,'full')[w-1:]; ac/=ac[0]+1e-12
        lo,hi=int(fs/90),int(fs/1.5)
        pk,_=sg.find_peaks(ac[:hi])
        pk=pk[pk>=lo]
        if len(pk)==0: rows.append((k/fs,0,0,0)); continue
        # first strong peak = event period
        strong=[p for p in pk if ac[p]>0.5*ac[pk].max()]
        p=strong[0]; rate=fs/p
        seg=x[k*d:(k+w)*d]; F,P=sg.welch(seg,sr,nperseg=4096); hf=P[F>1500].sum()/P.sum()
        rows.append((k/fs,np.sqrt((seg**2).mean()),rate,hf))
    print(n, f'{len(x)/sr:.1f}s')
    print('  '+'\n  '.join(f'{t:5.1f}s rms {r:.3f} events {ev:5.1f}/s -> {ev*10:4.0f} rpm  hf {h:.2f}' for t,r,ev,h in rows))
for n in sys.argv[1:]: scan(n)
