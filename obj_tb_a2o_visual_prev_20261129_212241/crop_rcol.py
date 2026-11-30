import sys
W, H = 560, 192
def load(path):
    vals = [int(v) for v in open(path).read().split()]
    return vals
def px(vals, y, x):
    i = (y*W + x)*3
    return (vals[i], vals[i+1], vals[i+2])
def show(vals, x0, x1, y0, y1):
    chars = ' .:-=+*#%@'
    for y in range(y0, y1):
        line = ''
        for x in range(x0, x1):
            p = px(vals, y, x)
            if abs(p[0]-0x68) < 14 and abs(p[1]-0x6a) < 14 and abs(p[2]-0x65) < 14:
                line += ' '
            else:
                b = (p[0]+p[1]+p[2])//3
                line += chars[min(9, b*10//256)]
        print(line)
for name in ['out_game0', 'out_kbd']:
    vals = load(f'obj_tb_a2o_visual/{name}.txt')
    print(f'=== {name} right column x[440,545) y[0,100) ===')
    show(vals, 440, 545, 0, 100)
    print()
