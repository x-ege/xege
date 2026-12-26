#include <graphics.h>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <cmath>
#include <chrono>
#include <cstring>

namespace {
constexpr int Width = 420;
constexpr int Height = 320;
struct FillCase {
    const char* name;
    bool aa;
    int pattern;
    int shape;
    bool clip;
    ege::ege_transform_matrix matrix;
};
// Pattern types: 0 solid, 1 solid alpha, 2 linear gradient, 3 path gradient,
// 4 ellipse gradient, 5 textured/premultiplied alpha.
const FillCase cases[] = {
    {"round-solid-noAA",false,0,0,false,{1,0,0,1,0,0}},
    {"round-alpha-AA",true,1,0,false,{1,0,0,1,0,0}},
    {"round-linear-AA",true,2,0,false,{1,0,0,1,0.25f,0.5f}},
    {"round-path-AA",true,3,0,true,{1,0,0,1,0,0}},
    {"round-ellipse",false,4,0,true,{0.85f,0.25f,-0.1f,0.8f,35,7}},
    {"round-texture-AA",true,5,0,true,{0.83f,0,0,0.92f,0.125f,0.375f}},
    {"concave-alpha",true,1,1,false,{1,0,0,1,0,0}},
    {"concave-rotated-linear",true,2,1,false,{0.8f,0.24f,-0.18f,0.9f,40,0}},
    {"self-crossing-solid",true,0,2,false,{1,0,0,1,0,0}},
    {"self-crossing-texture",true,5,2,true,{-0.8f,0,0,0.9f,360,0}},
    {"duplicates-horizontal",true,2,3,false,{1,0,0,1,0,0}},
    {"vertex-exact-subpixel",true,1,4,true,{1,0,0,1,0,0}},
    {"small-polygon-fallback",true,5,5,false,{1,0,0,1,0,0}},
    {"many-edge-fallback",false,1,6,false,{1,0,0,1,0,0}},
    {"sheared-texture",true,5,1,true,{1.02f,0.25f,0.12f,0.85f,-30,5}},
};

uint64_t checksum(const ege::color_t* pixels, size_t count)
{
    uint64_t result = UINT64_C(1469598103934665603);
    for (size_t index = 0; index < count; ++index) {
        result ^= static_cast<uint32_t>(pixels[index]);
        result *= UINT64_C(1099511628211);
    }
    return result;
}

bool render(const FillCase& c, std::FILE* output)
{
    ege::PIMAGE image = ege::newimage(Width, Height);
    if (!image) return false;
    ege::setbkcolor(EGERGB(22,36,53),image);
    ege::cleardevice(image);
    const uint64_t empty = checksum(ege::getbuffer(image), Width * Height);
    ege::setfillcolor(c.pattern == 1 ? EGEARGB(100,230,105,30) : EGERGB(230,105,30), image);
    ege::PIMAGE texture = nullptr;
    const ege::color_t a = EGEARGB(180,230,40,10), b = EGEARGB(110,30,190,230);
    if (c.pattern == 2) ege::ege_setpattern_lineargradient(20,30,a,330,240,b,image);
    if (c.pattern == 3) {
        const ege::ege_point diamond[]={{190,15},{360,150},{190,285},{20,150}};
        const ege::color_t colors[]={a,b,a,b};
        ege::ege_setpattern_pathgradient({190,150},EGEARGB(190,60,220,90),4,diamond,4,colors,image);
    }
    if (c.pattern == 4) ege::ege_setpattern_ellipsegradient({190,150},a,20,15,340,270,b,image);
    if (c.pattern == 5) {
        texture=ege::newimage(3,3);
        for (int y=0;y<3;++y) for (int x=0;x<3;++x)
            ege::putpixel(x,y,(x+y)%2 ? EGEARGB(128,90,20,40) : EGEARGB(255,20,180,220),texture);
        ege::ege_gentexture(true,texture);
        ege::ege_setpattern_texture(texture,0,0,3,3,image);
    }
    ege::ege_enable_aa(c.aa,image);
    ege::ege_set_transform(&c.matrix,image);
    if (c.clip) ege::setviewport(16,12,370,280,1,image);

    const ege::ege_point pts[]={{30,30},{155,40},{192,25},{205,100},{305,49},{350,130},
        {275,160},{343,254},{190,240},{143,275},{88,205},{24,175}};
    if (c.shape==0) ege::ege_fillroundrect(30,25,320,230,18,11,24,7,image);
    if (c.shape==1) ege::ege_fillpoly(12,pts,image);
    if (c.shape==2) {
        const ege::ege_point cross[]={{30,30},{343,254},{155,40},{275,160},
            {24,175},{305,49},{88,205},{350,130},{143,275},{192,25}};
        ege::ege_fillpoly(10,cross,image);
    }
    if (c.shape==3) {
        std::vector<ege::ege_point> duplicate(pts,pts+12);
        duplicate.insert(duplicate.begin()+3,duplicate[2]);
        duplicate.insert(duplicate.begin()+4,{170,25});
        duplicate.push_back(duplicate.front());
        ege::ege_fillpoly(duplicate.size(),duplicate.data(),image);
    }
    if (c.shape==4) {
        const ege::ege_point exact[]={{12.125f,20.125f},{120.375f,20.125f},
            {142.625f,45.375f},{300.875f,45.375f},{320.125f,130.625f},
            {270.375f,190.875f},{140.625f,235.125f},{42.875f,200.375f}};
        ege::ege_fillpoly(8,exact,image);
    }
    if (c.shape==5) {
        const ege::ege_point small[]={{30,30},{80,30},{50,70}};
        ege::ege_fillpoly(3,small,image);
    }
    if (c.shape==6) {
        std::vector<ege::ege_point> many;
        for (int i=0;i<530;++i) {
            const float theta=6.283185307f*i/530;
            many.push_back({100+50*std::cos(theta),100+50*std::sin(theta)});
        }
        ege::ege_fillpoly(many.size(),many.data(),image);
    }
    const ege::color_t* pixels=ege::getbuffer(image);
    const uint64_t digest=checksum(pixels,Width*Height);
    std::printf("%s %016llx\n",c.name,static_cast<unsigned long long>(digest));
    bool ok=digest!=empty;
    if(output)ok=std::fwrite(pixels,sizeof(*pixels),Width*Height,output)==Width*Height && ok;
    ege::delimage(image);
    if(texture)ege::delimage(texture);
    return ok;
}
}

int main(int argc,char**argv)
{
    if (argc==2 && std::strcmp(argv[1],"--large-fill")==0) {
        ege::PIMAGE image=ege::newimage(1480,920);
        if(!image)return 1;
        ege::setbkcolor(BLACK,image);ege::cleardevice(image);
        ege::setfillcolor(WHITE,image);ege::ege_enable_aa(true,image);
        const auto start=std::chrono::steady_clock::now();
        ege::ege_fillroundrect(30,30,1400,860,20,image);
        const double elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        const auto* pixels=ege::getbuffer(image);
        const bool ok=(pixels[400*1480+700]&0xffffffu)!=0 && (pixels[0]&0xffffffu)==0;
        ege::delimage(image);std::printf("Large antialiased fill %.1f ms\n",elapsed);
        return ok?0:1;
    }
    std::FILE* output=argc==2?std::fopen(argv[1],"wb"):nullptr;
    if(argc==2&&!output)return 1;
    bool ok=true;
    for(const FillCase& c:cases)ok=render(c,output)&&ok;
    if (output && std::fclose(output) != 0) ok = false;
    if(!ok)std::fprintf(stderr,"Fill contract produced an empty image or failed to write pixels.\n");
    return ok?0:1;
}
