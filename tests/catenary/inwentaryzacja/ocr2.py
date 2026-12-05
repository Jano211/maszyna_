# OCR kart: tabela czesci (bez linii tabeli) + numer karty ze stopki. python3 ocr2.py <pdf> <tag> [first last]
import sys, subprocess, os, cv2, numpy as np
pdf, tag = sys.argv[1], sys.argv[2]
n = int(subprocess.run(['pdfinfo', pdf], capture_output=True, text=True).stdout.split('Pages:')[1].split()[0])
first = int(sys.argv[3]) if len(sys.argv) > 3 else 1
last = int(sys.argv[4]) if len(sys.argv) > 4 else n
out = f'tests/catenary/inwentaryzacja/ocr/{tag}'; os.makedirs(out, exist_ok=True)
def clean(c):
    b = cv2.threshold(c, 0, 255, cv2.THRESH_BINARY_INV + cv2.THRESH_OTSU)[1]
    hk = cv2.getStructuringElement(cv2.MORPH_RECT, (60, 1)); vk = cv2.getStructuringElement(cv2.MORPH_RECT, (1, 60))
    lines = cv2.dilate(cv2.morphologyEx(b, cv2.MORPH_OPEN, hk) | cv2.morphologyEx(b, cv2.MORPH_OPEN, vk), np.ones((3, 3), np.uint8))
    return 255 - (b & ~lines)
def ocr(img, name, psm='6'):
    path = f'/tmp/{tag}_{name}.png'; cv2.imwrite(path, img)
    return subprocess.run(['tesseract', path, '-', '--psm', psm], capture_output=True, text=True).stdout
for p in range(first, last + 1):
    txt = f'{out}/t{p:03d}.txt'
    if os.path.exists(txt): continue
    base = f'/tmp/{tag}_page'
    subprocess.run(['pdftoppm', '-f', str(p), '-l', str(p), '-r', '300', '-gray', '-png', '-singlefile', pdf, base], check=True)
    im = cv2.imread(base + '.png', cv2.IMREAD_GRAYSCALE)
    if im is None: continue
    h, w = im.shape
    table = ocr(clean(im[int(h*0.2):int(h*0.93), int(w*0.40):w]), 'table')
    foot = ocr(clean(im[int(h*0.88):h, int(w*0.55):w]), 'foot', '6')
    open(txt, 'w').write('#FOOT\n' + foot + '\n#TABLE\n' + table)
    print(p, flush=True)
