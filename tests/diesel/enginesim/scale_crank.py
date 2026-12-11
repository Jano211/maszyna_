import json, math, sys
SRC="/mnt/user-data/uploads/Engine Simulator Playtest/assets/examples/single_cylinder_engine.json"
BORE=float(sys.argv[1]); OUT=sys.argv[2]
d=json.load(open(SRC)); m=d['model']
s=BORE/(2*0.0508); s2,s3=s*s,s**3
comp={c['id']:c['data'] for c in m['Component::Specification']}
CRANK={12,113,174,190,206,222,250,263,276,289,73,80,87,94}   # block, crankshaft, pistons, rods, mounts
# which specifications belong to the crank train: elements and attachment points whose parent body is in CRANK
crank_el=set(); crank_ap=set()
for i,c in comp.items():
    if c['parent']['id'] in CRANK:
        if c['type']==4: crank_el.add(c['detail']['id'])
        if c['type']==2: crank_ap.add(c['detail']['id'])
rb_of_spec={c['detail']['id']:i for i,c in comp.items() if c['type']==3}
def v3(v): return [x*s for x in v]
for e in m['RigidBody::Specification']:
    e['data']['defaultPosition']=v3(e['data']['defaultPosition'])     # every body moves with the bigger block
for e in m['RigidBodyElement::Specification']:
    if e['id'] not in crank_el: continue
    x=e['data']; x['position']=v3(x['position']); x['mass']*=s3
    for k in x['parameters']: x['parameters'][k]*=s
for e in m['AttachmentPoint::Specification']:
    if e['id'] not in crank_ap: continue
    x=e['data']; x['localPosition']=v3(x['localPosition']); dt=x['detail']
    for k in ('radius','depth','innerRadius','restLength'):
        if k in dt: dt[k]*=s
    if 'volume' in dt: dt['volume']*=s3
    if 'ks' in dt: dt['ks']*=s
    if 'kd' in dt: dt['kd']*=s2
for e in m['Instance::Specification']:
    e['data']['position']=v3(e['data']['position'])
# states: positions of all bodies; the gas of the cylinder (329) by its volume, the air box (674) as it was
inst={e['data']['specification']['id']:e['data']['detail']['id'] for e in d['state']['Component::Instance']}
cyl_state=inst.get(329)
for sec in ('state','reset'):
    for e in d[sec].get('RigidBody::State',[]):
        x=e['data']; x['position']=v3(x['position']); x['velocity']=[0.0,0.0,0.0]; x['angularVelocity']=0.0
    for e in d[sec].get('GasReservoirModel::State',[]):
        if e['id']==cyl_state:
            for k in ('volume','burnedVolume','unburnedVolume'): e['data'][k]*=s3
json.dump(d,open(OUT,'w'))
print('scale %.3f, cylinder gas state id %s'%(s,cyl_state), 'crank elements',len(crank_el),'crank attachments',len(crank_ap))
