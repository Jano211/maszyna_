import numpy as np, scipy.io.wavfile as w, scipy.signal as sg
for name in ['697_st43-idle-1','697_st43-idle-2','697_st43-idle-3','697_st43-idle-4']:
    sr,x=w.read(name+'.wav'); x=x.astype(float)/32768
    f,P=sg.welch(x,sr,nperseg=1<<16)
    m=(f>5)&(f<400)
    pk,_=sg.find_peaks(10*np.log10(P[m]+1e-20),prominence=6)
    fr=f[m][pk]; db=10*np.log10(P[m][pk])
    top=np.argsort(db)[::-1][:10]
    print(name, ' '.join(f"{fr[i]:.1f}({db[i]:.0f})" for i in sorted(top)))
    # harmonic product spectrum for fundamental 2..80Hz
    best=None
    for f0 in np.arange(2,80,0.05):
        s=sum(np.interp(f0*k,f,10*np.log10(P+1e-20)) for k in range(1,9))
        if best is None or s>best[1]: best=(f0,s)
    print('   HPS f0 %.2f Hz'%best[0])
