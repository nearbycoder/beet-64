"""Three tileable paint patterns packed into one texture for the orchard shader."""
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import gaussian_filter
from scipy.spatial import cKDTree

root = Path(__file__).resolve().parents[1]
rng = np.random.default_rng(763399)
n=512
def cloud(scale):
    a = gaussian_filter(rng.normal(size=(n,n)),scale,mode="wrap")
    return a/max(a.std(),.001)

stems=Image.new("L",(n,n),128)
d = ImageDraw.Draw(stems)
for _ in range(130):
    x,y=rng.integers(n,size=2)
    v=int(rng.choice([42,72,213,242]))
    s=rng.uniform(.4,1.5)
    for offx in [-n,0,n]:
        for offy in [-n,0,n]:
            d.polygon([(x+offx+a*s,y+offy+b*s) for a,b in
                      [(0,1),(-8,-8),(-2,-5),(1,-13),(3,-5),(9,-8),(4,0)]],v)
grass=.5+cloud(23)*.13+cloud(3)*.065+(np.array(stems)/255-.5)*.8
earth=.5+cloud(37)*.19+cloud(6)*.12+cloud(1)*.05
y,x=np.indices((n,n))
p=np.stack([x+8*cloud(31),y+9*cloud(35)],2)
dist=cKDTree(rng.uniform(0,n,(68,2)),boxsize=n).query(p,k=2)[0]
water=.42+cloud(31)*.092+np.exp(-.023*(dist[:,:,1]-dist[:,:,0])**2)*.28
packed=np.clip(np.stack([grass,earth,water],2),0,1)**(1/2.2)
Image.fromarray((packed*255).astype('uint8')).save(root/"Content/Garden/Grain.png")

# Encode tileable tangent normals in RG, roughness in blue and micro-occlusion
# in the linear alpha channel. Fine fracture lines separate broad stone cells.
crack=np.exp(-.23*(dist[:,:,1]-dist[:,:,0])**2)
height=.38*cloud(18)+.27*cloud(4.7)+.065*cloud(1.21)-.31*crack+.48*(grass-.5)
def diff(a,d):
    return (np.roll(a,1,d)-np.roll(a,-1,d))*.5
normal=np.stack((diff(height,1),diff(height,0),np.full_like(height,.64)),2)
normal/=np.linalg.norm(normal,axis=2,keepdims=True)
rough=np.clip(.56+.15*cloud(22)+.054*cloud(4.7)+crack*.12,.22,.96)
ao=np.clip(.992+.34*(height-gaussian_filter(height,4.3,mode="wrap"))-.21*crack,.55,1)
surface=np.stack([normal[:,:,0]*.5+.5,normal[:,:,1]*.5+.5,rough,ao],2)
surface[:,:,:3]**=1/2.2
Image.fromarray(np.uint8(surface*255)).save(root/"Content/Garden/Surface.png")
