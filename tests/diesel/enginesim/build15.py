import json, subprocess, sys
BORE=float(sys.argv[1]); TAG=sys.argv[2]
SRC="/mnt/user-data/uploads/Engine Simulator Playtest/assets/examples/single_cylinder_engine.json"
subprocess.run(['python3','scale_crank.py',str(BORE),'tmp.json'],check=True)
s=BORE/(2*0.0508)
o=json.load(open(SRC)); om={e['id']:e['data']['mass'] for e in o['model']['RigidBodyElement::Specification']}
def finish(out, flow):
    d=json.load(open('tmp.json')); m=d['model']; comp={c['id']:c['data'] for c in m['Component::Specification']}
    crank_el={comp[k['id']]['detail']['id'] for k in comp[113]['children'] if comp[k['id']]['type']==4}
    for e in m['RigidBodyElement::Specification']:
        if e['id'] in crank_el: e['data']['mass']=om[e['id']]*s     # light crankshaft
    if flow:
        for e in m['AttachmentPoint::Specification']:
            if e['data']['type']==11: e['data']['detail']['radius']*=s
        for e in m['Tube::Specification']: e['data']['area']=[a*s*s for a in e['data']['area']]
    json.dump(d,open(out,'w')); subprocess.run(['python3','fmt.py',out]); print(out)
finish(f'{TAG}_lekki_wal.json',False)
finish(f'{TAG}_lekki_wal_przeplyw.json',True)
