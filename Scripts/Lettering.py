"""High resolution wordmark, outline font atlas and hand-drawn HUD icons."""
from pathlib import Path
from math import sin, cos, pi
import struct
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageChops, ImageColor
from scipy.ndimage import distance_transform_edt as distance

root=Path(__file__).resolve().parents[1]
out=root/"Content/Garden"
ink="#251742"
side="#572050"
cream="#fffbe2"
gold="#ffb322"

def rgba(size):
    return Image.new('RGBA',size)

def stamp(im,mask,color,x=0,y=0):
    fill=Image.new('RGBA',mask.size,color)
    fill.putalpha(mask)
    im.alpha_composite(fill,(int(x),int(y)))

def blend_mask(im,mask,stops,y0,y1):
    t=np.clip((np.arange(im.height)-y0)/float(y1-y0),0,1)
    steps,colors=zip(*stops)
    colors=np.array([ImageColor.getrgb(col) for col in colors])
    data=np.array([np.interp(t,steps,c) for c in colors.T]).T
    img=Image.fromarray(np.uint8(data[:,None,:])).resize(im.size)
    img.putalpha(mask)
    im.alpha_composite(img)

def offset(m,dx,dy):
    result=Image.new('L',m.size)
    result.paste(m,(dx,dy))
    return result

def star(d,x,y,r,fill,ratio=.82):
    d.polygon([(x+a*r*ratio,y+b*r) for a,b in [(0,-1),(.23,-.31),(1,0),(.25,.25),(0,1),(-.24,.28),(-1,0),(-.23,-.25)]],fill)

def bez(a,b,c,n=25):
    return [tuple(x*(1-i/n)**2+2*y*i/n*(1-i/n)+z*(i/n)**2 for x,y,z in zip(a,b,c)) for i in range(n+1)]

def leaf(d,a,b,c,e,outline=True):
    d.polygon(bez(a,b,c)+bez(c,e,a),ink if outline else '#0f9c4a')
    if outline:
        mid=np.mean([a,b,c,e],axis=0)
        a,b,c,e=[tuple(mid+(np.array(u)-mid)*.81) for u in [a,b,c,e]]
    d.polygon(bez(a,b,c)+bez(c,e,a),'#3cbf44')
    d.polygon(bez(a,b,c)+[a],'#a5ef30')
    d.polygon(bez(a,e,c)+[a],'#34bd35')
    d.line([a,tuple(.62*np.array(c)+.38*np.array(a))],fill='#13763e',width=10)

def logo():
    board=rgba((1440,830))
    d=ImageDraw.Draw(board)
    leaf(d,(349,266),(118,246),(88,62),(314,35))
    leaf(d,(324,254),(257,52),(507,16),(528,211))
    for a,b,r in [(86,581,51),(1181,133,48),(1310,247,25),(715,642,47),(624,700,23),(260,649,21)]:
        star(d,a,b,r+16,ink)
        star(d,a,b,r,gold)
        star(d,a-3,b-7,r*.67,cream)
    letters=[]
    for i,(ch,cx,cy,size,angle) in enumerate([
        ("B",232,383,497,11),("E",521,345,471,4),("E",781,323,470,0),("T",1069,317,489,-8),
        ("6",978,570,411,8),("4",1214,552,403,-8)]):
        font=ImageFont.truetype(root/"Art/Fonts/titanone.ttf",size)
        m=Image.new('L',(650,650))
        ImageDraw.Draw(m).text((325,326),ch,font=font,anchor="mm",fill=255)
        m=m.rotate(angle,resample=Image.Resampling.BICUBIC)
        l,u,r,b=m.getbbox()
        x=int(cx-(l+r)/2); y=int(cy-(u+b)/2)
        field=distance(np.asarray(m)<80)
        inside=distance(np.asarray(m)>=80)
        def dilate(px): return Image.fromarray(np.uint8(255*np.clip(px-field+.55,0,1)))
        for n in [57,40,23,10,0]:
            stamp(board,dilate(32 if i<4 else 29),ink,x+n*.24,y+n)
        letters.append((i,x,y,m,u,b,inside,field))
    for i,x,y,m,u,b,inside,field in letters:
        def line(px):return Image.fromarray(np.uint8(255*np.clip(px-field+.62,0,1)))
        for n in [46,34,22,10,0]: stamp(board,line(20),side if n>=30 else '#892346',x+n*.24,y+n)
        stamp(board,line(18),ink,x,y)
        stamp(board,line(8),'#ff9625' if i<4 else '#ab2049',x,y+9)
        stamp(board,line(7),cream if i<4 else '#fff1ae',x,y)
        lit=rgba(m.size)
        stops=([(0,'#fffbd3'),(.35,'#ffe86a'),(.68,'#ffdc2b'),(1,'#ffac16')] if i<4 else
               [(0,'#ff9954'),(.38,'#ff593d'),(1,'#ef1f50')])
        blend_mask(lit,m,stops,u,b)
        hi=ImageChops.subtract(m,offset(m,0,17))
        lo=ImageChops.subtract(m,offset(m,0,-21))
        stamp(lit,hi,'#fffbd8' if i<4 else '#ffc587')
        stamp(lit,lo,'#fb9120' if i<4 else '#b41c4c')
        # Short specular marks just inside the top-left of the bevel.
        line_at=np.logical_and(inside>25,inside<35)
        xx,yy=np.meshgrid(np.arange(650),np.arange(650))
        hl=np.logical_and(line_at,((xx-248)/49)**2+((yy-u-39)/45)**2 < 1)
        stamp(lit,Image.fromarray(np.uint8(hl)*255).filter(ImageFilter.GaussianBlur(1.6)),cream)
        board.alpha_composite(lit,(x,y))
    d=ImageDraw.Draw(board)
    for a,b,r in [(140,273,27),(937,219,25),(1170,509,15)]:
        star(d,a,b,r,'#fffdf4')
    board.save(out/"Title.png")

def lettering():
    # 16 x 6 cells of 128 px per layer, two typefaces with independent strokes.
    atlas=rgba((2048,3072))
    widths=[]
    for kind,fontname in enumerate(['titanone','fredoka']):
        font=ImageFont.truetype(root/f"Art/Fonts/{fontname}.ttf",94)
        if kind==1: font.set_variation_by_axes([660,100])
        for k in range(96):
            char=chr(32+k)
            widths.append(font.getlength(char))
            for stroke in [0,1]:
                cell=Image.new('L',(128,128))
                d=ImageDraw.Draw(cell)
                d.text((64,96),char,font=font,anchor='ms',fill=255,stroke_width=stroke*(8 if kind==0 else 6))
                stamp(atlas,cell,'white',k%16*128,(k//16+kind*12+stroke*6)*128)
    atlas.save(out/"Letters.png")
    (out/"Widths.bin").write_bytes(struct.pack("<192f",*widths))

def icons():
    atlas=rgba((1024,1024))
    for i in range(16):
        a=rgba((256,256))
        d=ImageDraw.Draw(a)
        if i==0:
            d.ellipse((2,2,253,253),'white')
        if i in (1,2):
            # A rounded, folded heart with a heavy outline.
            poly=bez((128,65),(23,-19),(16,90))+bez((16,90),(10,149),(128,235))
            poly+=[(256-x,y) for x,y in poly[::-1]]
            def heart(f,shift=0):
                return [(128+(x-128)*f,126+(y-126)*f+shift) for x,y in poly]
            d.polygon(poly,ink)
            d.polygon(heart(.85),'#a31a51' if i==1 else '#51426a')
            d.polygon(heart(.81,-8),'#ff375b' if i==1 else '#665677')
            if i==1:
                d.ellipse((55,59,100,87),'#ffad9d')
                d.ellipse((49,88,65,104),cream)
        if i==3:
            p=bez((132,51),(24,112),(55,193))+bez((55,193),(118,291),(196,202))+bez((196,202),(241,132),(132,51))
            d.polygon(p,ink)
            d.polygon([(128+(x-128)*.80,144+(y-144)*.84) for x,y in p],'#ff9d0a')
            d.ellipse((69,105,180,207),'#ffe02d')
            d.ellipse((83,119,114,159),cream)
            d.ellipse((85,164,102,177),cream)
            leaf(d,(131,83),(48,106),(29,24),(120,4))
            leaf(d,(126,84),(139,-5),(230,15),(212,98))
        if i in (4,5):
            for r,col in [(46,ink),(33,'#ffbc15' if i==4 else '#675478')]:
                for k in range(9):
                    x,y=128+76*sin(k*2*pi/9),128-76*cos(k*2*pi/9)
                    d.ellipse((x-r,y-r,x+r,y+r),col)
            d.ellipse((59,59,197,197),'#cd5606' if i==4 else ink)
            d.ellipse((69,69,187,182),'#ffe03c' if i==4 else '#5d4e70')
            if i==4:
                for x in (106,148):d.ellipse((x-8,97,x+8,130),ink)
                d.arc((113,122,144,151),14,166,fill=ink,width=7)
        if i==6:
            d.arc((60,11,196,175),175,365,fill=cream,width=30)
            d.rounded_rectangle((34,90,222,228),27,cream)
            d.ellipse((105,125,151,171),ink);d.rounded_rectangle((119,145,137,198),6,ink)
        if i==7:
            d.polygon([(38,29),(224,128),(38,227),(74,128)],'white')
        if i==8:
            star(d,128,128,124,'white')
        if i==9:
            d.polygon([(34,61),(220,61),(220,213),(128,169),(34,213)],'white')
        if i==10:
            d.line([(37,134),(93,192),(217,61)],fill='white',width=39,joint="curve")
        if i==11:
            d.polygon([(122,12),(28,208),(127,163),(228,208)],'white')
        if i==12:
            d.ellipse((22,43,234,239),ink)
            d.ellipse((34,51,222,223),'#ff3357')
            d.ellipse((61,82,116,162),cream)
            d.ellipse((139,82,194,162),cream)
            d.ellipse((73,94,110,151),ink)
            d.ellipse((148,94,185,151),ink)
            for x in [91,165]: d.ellipse((x-8,99,x+5,114),'white')
            d.arc((91,147,164,190),20,160,fill=ink,width=11)
            leaf(d,(130,72),(67,77),(39,11),(122,3))
            leaf(d,(128,72),(134,-3),(213,6),(207,75))
            a.save(root/'assets'/'Beet.png')
            icon=root/'Build/Windows'
            icon.mkdir(parents=True,exist_ok=True)
            a.save(icon/'Application.ico',sizes=[(16,16),(24,24),(32,32),(48,48),(64,64),(128,128),(256,256)])
        if i==13:
            d.polygon([(33,44),(168,44),(230,95),(168,144),(33,144)],gold)
            d.line((43,24,43,235),fill=cream,width=23)
        if i==14:
            d.polygon([(53,104),(69,63),(112,40),(141,40),(177,56),(203,105),(213,150),(229,172),(224,188),(33,188),(27,175),(44,147)],gold)
            d.ellipse((94,191,161,233),gold);d.ellipse((106,16,148,61),gold)
        if i==15:
            d.line([(23,72),(128,172),(233,72)],fill='white',width=36,joint="curve")
        atlas.alpha_composite(a,(i%4*256,i//4*256))
    atlas.save(out/"Icons.png")

logo()
lettering()
icons()
