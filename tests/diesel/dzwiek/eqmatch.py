import numpy as np, scipy.signal as sg, scipy.io.wavfile as w
from cycle import load
SR=44100
def spectrum(x,sr):
    f,P=sg.welch(x,sr,nperseg=4096); return f,P
def smooth_db(f,P,width=1/3):
    # third-octave smoothing in dB
    out=np.empty_like(P)
    for i,fc in enumerate(f):
        if fc<=0: out[i]=P[i]; continue
        m=(f>=fc*2**(-width/2))&(f<=fc*2**(width/2)); out[i]=P[m].mean()
    return 10*np.log10(out+1e-20)
def match(name, refs, weights):
    sr,x=load(name)
    x=sg.resample_poly(x,2,1) if sr==22050 else x
    f,P=spectrum(x,SR); S=smooth_db(f,P)
    T=np.zeros_like(S)
    for (rn,wgt) in zip(refs,weights):
        sr2,y=load(rn); f2,P2=spectrum(y,sr2); T+=wgt*smooth_db(f2,P2)
    g=np.clip(T-S,-12,12); g[f>10500]=0   # the 22 kHz recording has nothing above 11 kHz: leave it
    fir=sg.firwin2(2049,np.r_[f/(SR/2)][:len(f)],10**(g/20))
    y=sg.fftconvolve(x,fir,'same')
    # level: the same rms as the references weighted
    ref_rms=sum(wgt*np.sqrt((load(rn)[1]**2).mean()) for rn,wgt in zip(refs,weights))
    y*=ref_rms/np.sqrt((y**2).mean())
    return y
if __name__=='__main__':
    for n,refs,wts in [('20786_st43-idle-2',['697_st43-idle-2','697_st43-idle-3'],[0.62,0.38]),
                       ('20786_st43-idle-4',['697_st43-idle-3','697_st43-idle-4'],[0.98,0.02])]:
        y=match(n,refs,wts)
        w.write(n+'_eq.wav',SR,(np.clip(y,-1,1)*32767).astype(np.int16))
        print('ok',n)
