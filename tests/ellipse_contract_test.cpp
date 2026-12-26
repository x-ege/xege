#include <graphics.h>
#include <cstdio>
#include <functional>
using namespace ege;
static const int W=640,H=480;
static int failures=0;
static bool lit(PIMAGE p,int x,int y){return (getpixel(x,y,p)&0x00ffffffu)!=0;}
static bool near(PIMAGE p,int x,int y,int d=2){
 for(int j=y-d;j<=y+d;++j) for(int i=x-d;i<=x+d;++i)
   if(i>=0&&j>=0&&i<W&&j<H&&lit(p,i,j))return true;
 return false;
}
static void check(bool b,const char* name,const char* desc){
 if(!b){std::fprintf(stderr,"FAIL %s: %s\n",name,desc);++failures;}
}
static void run(const char* name,std::function<void(PIMAGE)> draw,std::function<void(PIMAGE,const char*)> test){
 PIMAGE p=newimage(W,H); if(!p){++failures;return;}
 setbkcolor(BLACK,p); cleardevice(p);setcolor(WHITE,p);setfillstyle(SOLID_FILL,WHITE,p);
 int before=failures;draw(p);test(p,name);delimage(p);
 if(failures==before)std::printf("PASS %s\n",name);
}
static void full(PIMAGE p,const char*n,int x,int y,int rx,int ry,bool filled){
 check(near(p,x-rx,y),n,"left edge");check(near(p,x+rx,y),n,"right edge");
 check(near(p,x,y-ry),n,"top edge");check(near(p,x,y+ry),n,"bottom edge");
 check(lit(p,x,y)==filled,n,"center fill");check(!near(p,x+rx+12,y),n,"right exterior");
 check(!near(p,x-rx-12,y),n,"left exterior");check(!near(p,x,y+ry+12),n,"bottom exterior");
}
static void quadrant(PIMAGE p,const char*n,bool filled,bool radial){
 check(near(p,320,180),n,"right endpoint");check(near(p,240,130),n,"top endpoint");
 check(near(p,297,145,3),n,"upper-right arc");
 check(!near(p,160,180),n,"left excluded");check(!near(p,240,230),n,"bottom excluded");
 check(lit(p,260,160)==filled,n,"inside wedge fill");
 if(radial)check(near(p,280,180),n,"radial center to right");
 else check(!near(p,280,180),n,"no radial stroke");
}
int main(){
 run("circle",[](PIMAGE p){circle(240,180,80,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,80,false);});
 run("circlef",[](PIMAGE p){circlef(240.0f,180.0f,80.0f,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,80,false);});
 run("ellipse",[](PIMAGE p){ellipse(240,180,0,360,80,50,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,50,false);});
 run("ellipsef",[](PIMAGE p){ellipsef(240.0f,180.0f,0.0f,360.0f,80.0f,50.0f,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,50,false);});
 run("fillellipse",[](PIMAGE p){fillellipse(240,180,80,50,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,50,true);});
 run("solidellipse",[](PIMAGE p){solidellipse(240,180,80,50,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,50,true);});
 run("solidcircle",[](PIMAGE p){solidcircle(240,180,80,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,80,true);});
 run("solidcirclef",[](PIMAGE p){solidcirclef(240.0f,180.0f,80.0f,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,80,true);});
 run("arc",[](PIMAGE p){arc(240,180,0,90,80,p);},[](PIMAGE p,const char*n){
   check(near(p,320,180),n,"right endpoint");check(near(p,240,100),n,"top endpoint");
   check(near(p,297,123,3),n,"upper-right arc");check(!near(p,160,180),n,"left excluded");
   check(!near(p,240,260),n,"bottom excluded");check(!near(p,280,180),n,"no radial stroke");
 });
 run("ellipse quarter arc",[](PIMAGE p){ellipse(240,180,0,90,80,50,p);},[](PIMAGE p,const char*n){quadrant(p,n,false,false);});
 run("pie",[](PIMAGE p){pie(240,180,0,90,80,50,p);},[](PIMAGE p,const char*n){quadrant(p,n,false,true);});
 run("fillpie",[](PIMAGE p){fillpie(240,180,0,90,80,50,p);},[](PIMAGE p,const char*n){quadrant(p,n,true,true);});
 run("sector",[](PIMAGE p){sector(240,180,0,90,80,50,p);},[](PIMAGE p,const char*n){quadrant(p,n,true,true);});
 run("solidpief",[](PIMAGE p){solidpief(240.0f,180.0f,0.0f,90.0f,80.0f,50.0f,p);},[](PIMAGE p,const char*n){quadrant(p,n,true,true);});
 run("ege_fillellipse odd bbox",[](PIMAGE p){ege_fillellipse(160,130,161,101,p);},[](PIMAGE p,const char*n){full(p,n,240,180,80,50,true);});
 std::printf("ellipse contract failures=%d\n",failures);return failures?1:0;
}
