"""Original, high-contrast control glyphs for the in-game prompts and touch HUD."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

root=Path(__file__).resolve().parents[1]
atlas=Image.new("RGBA",(2048,1024))
s=3
ink="#22183e"
milk="#fffce9"

def coords(points):
    return tuple(int(round(v*s)) for v in points)
def poly(points,c):
    d.polygon(coords(points),c)
def ball(x,y,r,c,outline=None,w=1):
    d.ellipse(coords((x-r,y-r,x+r,y+r)),c,outline,s*w)
def line(points,c,w):
    d.line(coords(points),c,s*w,joint="curve")
def box(area,r,c,edge=None,w=1):
    d.rounded_rectangle(coords(area),r*s,c,edge,s*w)
def text(x,y,t,size,col,outline=None,w=0):
    face=ImageFont.truetype(str(root/"Art/Fonts/titanone.ttf"),size*s)
    x0,y0,x1,y1=d.textbbox((0,0),t,font=face)
    d.text((s*x-(x0+x1)/2,s*y-(y0+y1)/2),t,col,face,stroke_width=w*s,stroke_fill=outline)
def arc(x,y,r,a,b,c,w):
    d.arc(coords((x-r,y-r,x+r,y+r)),a,b,c,s*w)
def round_button(color,light,shadow):
    ball(128,131,118,ink)
    ball(128,128,107,shadow)
    ball(128,119,101,color)
    arc(128,121,96,207,311,light,8)
    arc(128,121,92,214,264,milk,4)
    ball(59,72,6,milk)
    ball(189,186,4,light)
def start():
    global d,im
    im=Image.new("RGBA",(256*s,256*s))
    d=ImageDraw.Draw(im)
def tile(i):
    atlas.paste(im.resize((256,256),Image.Resampling.LANCZOS),((i%8)*256,(i//8)*256))

colors=[("#3eb94f","#abf67d","#077937"),("#e63a3d","#ff8675","#97183b"),
        ("#1889f4","#84e6ff","#2046a7"),("#ffbf24","#fff490","#d07616")]
for i,key in enumerate("ABXY"):
    start()
    round_button(*colors[i])
    text(128,129,key,156,milk if i!=3 else ink,ink,5 if i!=3 else 0)
    tile(i)
for i,key in enumerate(["LB","RB"],4):
    start()
    box((7,47,249,210),52,ink)
    box((15,54,241,194),44,"#9b91bf")
    box((18,55,238,179),38,milk)
    text(128,118,key,92,ink)
    tile(i)
for i,key in enumerate(["LT","RT"],23):
    start()
    box((31,11,225,239),73,ink)
    box((39,20,217,228),64,"#9b91bf")
    box((43,22,213,201),59,milk)
    text(128,120,key,88,ink)
    tile(i)
for i in range(6,12):
    start()
    ball(128,131,119,ink)
    ball(128,125,107,"#b8b7d6")
    ball(128,121,101,"#38314f")
    arc(127,121,92,218,327,"#776f94",7)
    if i in (6,7,8):
        ball(128,129,83,"#18172b")
        ball(128,121,77,"#585571")
        ball(128,122,64,"#292642")
        text(128,123,["LS","RS","RS"][i-6],71,milk)
        if i==8:
            poly([112,195,144,195,128,210],milk)
    if i==9:
        box((93,39,163,204),13,milk)
        box((44,87,212,157),13,milk)
        for k in range(4):
            import math
            a=k*math.pi/2
            u,v=math.sin(a),math.cos(a)
            poly([128+u*74,122+v*74,128+u*48+v*14,122+v*48-u*14,
                  128+u*48-v*14,122+v*48+u*14],ink)
    if i==10:
        box((58,70,151,147),6,None,milk,11)
        box((104,102,198,179),6,ink,milk,11)
    if i==11:
        for y in (80,124,168): box((60,y-9,196,y+9),8,milk)
    tile(i)

for i,key in enumerate(["Jump","Dash","Slam","Focus","Center","Map","Pause"],12):
    start()
    palette=[("#ffc938","#ffef74","#ed861a"),("#338fea","#85e8ff","#3151ae"),
             ("#ed4361","#ffaaa1","#a21d50"),("#22a988","#affc9a","#09766a"),
             ("#494070","#958ab4","#261c44"),("#494070","#958ab4","#261c44"),
             ("#494070","#958ab4","#261c44")][i-12]
    round_button(*palette)
    c=ink if i==12 else milk
    if i==12:
        poly([128,41,185,101,151,101,151,138,105,138,105,101,71,101],c)
        box((105,145,151,152),3,c)
        line((76,124,76,138),c,7)
        line((180,124,180,138),c,7)
    if i==13:
        for k in (82,133):
            poly([k,56,k+30,56,k+71,103,k+30,150,k,150,k+38,103],c)
        for k in range(3): box((54-k*5,83+k*17,89-k*5,90+k*17),3,c)
    if i==14:
        poly([108,47,148,47,148,88,182,88,128,137,74,88,108,88],c)
        box((71,144,185,152),4,c)
        for x,k in [(74,-1),(182,1)]: line((x,131,x+k*13,118),c,8)
    if i==15:
        ball(128,100,42,None,c,11)
        ball(128,100,13,c)
        for k in (-1,1):
            line((128,100+k*66,128,100+k*37),c,10)
            line((128+k*66,100,128+k*37,100),c,10)
    if i==16:
        box((64,85,191,169),19,milk)
        box((95,64,159,100),9,milk)
        ball(128,124,32,ink)
        ball(128,124,20,"#8ff2e5")
        arc(128,121,82,37,133,milk,11)
        poly([49,154,95,174,65,197],milk)
    if i==17:
        for k in range(3):
            x=57+k*47
            y=85 if k%2==0 else 61
            z=61 if k%2==0 else 85
            poly([x,y,x+43,z,x+43,z+85,x,y+85],["#fff9e8","#e1c89a","#fff6d4"][k])
        ball(126,93,25,"#df3658")
        poly([102,99,150,99,126,138],"#df3658")
        ball(126,93,10,milk)
    if i==18:
        for x in (97,159): box((x-16,70,x+16,178),9,c)
    if i in range(12,16):
        text(128,185,key,48 if key!="Focus" else 44,c,None if i==12 else ink,0 if i==12 else 3)
    tile(i)

start()
ball(128,128,119,(25,16,47,110),(255,254,237,190),5)
ball(128,128,107,(48,31,74,70),(224,240,255,105),2)
for x,y in ((128,36),(36,128),(220,128),(128,220)):
    ball(x,y,6,(255,254,238,141))
tile(19)
start()
round_button("#ffcc46","#fff6ad","#b65d38")
ball(128,119,65,"#f1a53a","#fff0a8",7)
ball(128,115,57,"#ffdc71")
tile(20)
start()
box((18,57,234,207),25,ink)
box((25,64,227,194),21,"#ada9cc")
box((28,65,224,178),19,milk)
line((87,91,61,118,87,144),ink,13)
line((63,118,184,118,184,87),ink,13)
tile(21)
start()
for k in [88,168]:
    line((k,76,k,179),milk,10)
    arc(k,76,24,180,360,milk,10)
arc(89,144,57,2,122,milk,9)
line((193,86,217,117,186,137),milk,10)
tile(22)
atlas.save(root/"Content/Garden/Controls.png")
