import json, math, sys, copy
SRC="/mnt/user-data/uploads/Engine Simulator Playtest/assets/examples/single_cylinder_engine.json"
d=json.load(open(SRC))
bore_src=2*0.0508            # the example: 4 in bore (piston radius 0.0508 m)
import sys
BORE=float(sys.argv[1]) if len(sys.argv)>1 else 0.280
s=BORE/bore_src
s2,s3=s*s,s**3
def v3(v): return [x*s for x in v]
m=d['model']
for e in m['RigidBody::Specification']:
    e['data']['defaultPosition']=v3(e['data']['defaultPosition'])
for e in m['RigidBodyElement::Specification']:
    x=e['data']; x['position']=v3(x['position']); x['mass']*=s3
    for k in x['parameters']: x['parameters'][k]*=s
for e in m['AttachmentPoint::Specification']:
    x=e['data']; x['localPosition']=v3(x['localPosition']); dt=x['detail']
    for k in ('radius','depth','innerRadius','restLength'):
        if k in dt: dt[k]*=s
    if 'volume' in dt: dt['volume']*=s3
    # a spring as stiff and damped for its bigger mass, so its motion keeps its shape, slower by the scale
    if 'ks' in dt: dt['ks']*=s
    if 'kd' in dt: dt['kd']*=s2
for e in m['Tube::Specification']:
    x=e['data']; x['dx']=[v*s for v in x['dx']]; x['area']=[v*s2 for v in x['area']]
for e in m['Instance::Specification']:
    e['data']['position']=v3(e['data']['position'])
for e in m['EngineController::Specification']:
    x=e['data']; x['revLimiterMaxSpeed']=885/60*2*math.pi; x['revLimiterReleaseSpeed']=870/60*2*math.pi
for sec in ('state','reset'):
    for e in d[sec].get('RigidBody::State',[]):
        x=e['data']; x['position']=v3(x['position']); x['velocity']=v3(x['velocity'])
        x['angularVelocity']=0.0; x['velocity']=[0.0,0.0,0.0]
    for e in d[sec].get('GasReservoirModel::State',[]):
        x=e['data']
        for k in ('volume','burnedVolume','unburnedVolume'): x[k]*=s3
OUT=sys.argv[2] if len(sys.argv)>2 else "st43_1cyl_skala.json"
json.dump(d,open(OUT,"w"))
print('scale %.3f'%s)
