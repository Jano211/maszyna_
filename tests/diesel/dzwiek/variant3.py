import numpy as np, scipy.signal as sg
import synth
from cycle import load
from align import cycle_profile, NB
SR=44100
def build(srcs, zone=20.0):
    X=[load(n)[1] for n,_ in srcs]; offs=[0.0]
    for i in range(1,len(srcs)):
        ref=cycle_profile(X[i-1],srcs[i-1][1],offs[-1]); p=cycle_profile(X[i],srcs[i][1])
        cc=np.real(np.fft.ifft(np.fft.fft(ref)*np.conj(np.fft.fft(p)))); k=int(np.argmax(cc))
        offs.append(((-k)%NB)/NB*120.0/srcs[i][1])
    def one(i,rpm_of_t,dur):
        x,rs=X[i],srcs[i][1]; Ps=10.0/rs; o=offs[i]
        out=np.zeros(int((dur+1)*SR)); t=0.0; j=0; cyc=0
        ncyc=max(1,(int((len(x)/SR-o)/Ps)-2)//12-1); h=int(round(Ps*SR)); win=np.hanning(2*h)
        while t<dur:
            k=(cyc%ncyc)*12+(j%12)+1; c=int(round((o+k*Ps)*SR)); g=x[c-h:c+h]*win
            n=int(round(t*SR)); a=max(0,n-h); out[a:n+h]+=g[a-(n-h):]
            t+=10.0/rpm_of_t(t); j+=1
            if j%12==0: cyc+=1
        return out[:int(dur*SR)]
    def blend(rpm_of_t,dur):
        rs=[r for _,r in srcs]; n=int(dur*SR); tt=np.arange(n)/SR
        rr=np.interp(tt,tt[::64],[rpm_of_t(t) for t in tt[::64]]); out=np.zeros(n)
        mids=[(rs[i]+rs[i+1])/2 for i in range(len(rs)-1)]
        for i in range(len(rs)):
            lo=-1e9 if i==0 else mids[i-1]; hi=1e9 if i==len(rs)-1 else mids[i]
            wg=np.minimum(np.clip((rr-(lo-zone))/(2*zone),0,1),np.clip(((hi+zone)-rr)/(2*zone),0,1))
            if wg.max()>0: out+=one(i,rpm_of_t,dur)[:n]*np.sqrt(wg)
        return out
    return blend
ramp=lambda t: 350+400*min(t/12,1) if t<14 else 750-400*min((t-14)/10,1)
b=build([('697_st43-idle-1',351.7),('20786_st43-idle-4_eq',595.2),('697_st43-idle-4',723.4)])
synth.save('out/rozbieg_3_sample.wav',b(ramp,24.0))
print('ok')
