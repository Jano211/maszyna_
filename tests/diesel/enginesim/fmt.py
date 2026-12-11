import json,re,sys
f=sys.argv[1]; d=json.load(open(f))
s=json.dumps(d,indent=4).replace('\n','\r\n')
s=re.sub(r'-?\d+(?:\.\d+)?e-0?\d+',lambda m:('%.20f'%float(m.group(0))).rstrip('0'),s)
open(f,'w',newline='').write(s)
