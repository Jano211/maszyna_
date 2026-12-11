import numpy as np, scipy.signal as sg
from cycle import load, sync_score
SR=44100
NB=720
def cycle_profile(x,rs,offset=0.0):
    """low-band envelope of the 720 deg cycle, averaged over the recorded cycles, from offset [s]"""
    sos=sg.butter(2,[25,300],'band',fs=SR,output='sos'); y=sg.sosfiltfilt(sos,x)
    env=np.abs(sg.hilbert(y)); env=sg.sosfiltfilt(sg.butter(2,120,fs=SR,output='sos'),env)
    T=120.0/rs; N=int((len(x)/SR-offset)/T)-1
    t=offset+np.arange(N*NB)/NB*T
    prof=np.interp(t,np.arange(len(x))/SR,env).reshape(N,NB).mean(0)
    return prof-prof.mean()
def best_offset(x,rs,ref):
    """offset [s] so that the cycle of x starts at the crank angle of ref's"""
    p=cycle_profile(x,rs)
    cc=np.real(np.fft.ifft(np.fft.fft(ref)*np.conj(np.fft.fft(p))))
    # shift k bins: p rolled by k matches ref
    k=int(np.argmax(cc)); 
    score=cc[k]/(np.linalg.norm(ref)*np.linalg.norm(p))
    off=((-k)%NB)/NB*120.0/rs
    return off,score
