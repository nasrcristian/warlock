#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include <errno.h>
#include <math.h>


#define WIDTH 1400
#define HEIGHT 1400

#define SEEDS_COUNT 64
#define SEED_RAD 5

#define BACKGROUND_COLOR 0x181818
#define COLOR_WHITE 0xFFFFFF
#define COLOR_RED 0x0000FF
#define COLOR_GREEN 0x00FF00
#define COLOR_BLUE 0xFF0000



#define OUT_FILE_PATH "render.ppm"

typedef struct {
    int x; int y;
} Point;

typedef uint32_t Pixel32;


#define GRUV_GREEN  0xff7cc08e
#define GRUV_BLUE  	0xff888545
#define GRUV_RED    0xff1d24cc
#define GRUV_YELL   0xff2199d7
#define GRUV_GREY   0xff36383c

static const Pixel32 palette[] = {
  COLOR_WHITE ^ GRUV_GREEN,
  COLOR_WHITE ^ GRUV_BLUE,
  COLOR_WHITE ^ GRUV_RED,
  COLOR_WHITE ^ GRUV_YELL,
  COLOR_WHITE ^ GRUV_GREY,
  COLOR_BLUE ^ GRUV_GREEN,
  COLOR_BLUE ^ GRUV_BLUE,
  COLOR_BLUE ^ GRUV_RED,
  COLOR_BLUE ^ GRUV_YELL,
  COLOR_BLUE ^ GRUV_GREY,
  COLOR_GREEN ^ GRUV_GREEN,
  COLOR_GREEN ^ GRUV_BLUE,
  COLOR_GREEN ^ GRUV_RED,
  COLOR_GREEN ^ GRUV_YELL,
  COLOR_RED ^ GRUV_GREY,
  COLOR_RED ^ GRUV_GREEN,
  COLOR_RED ^ GRUV_BLUE,
  COLOR_RED ^ GRUV_RED,
  COLOR_RED ^ GRUV_YELL,
  COLOR_RED ^ GRUV_GREY
};

static size_t palette_count = sizeof(palette) / sizeof(palette[0]);

static Pixel32 image[WIDTH][HEIGHT];
static Point seeds[SEEDS_COUNT];


int sqr_dist(int x0, int y0, int xn, int yn){
    int dx = x0 - xn;
    int dy = y0 - yn;

    return dx*dx + dy*dy;

}

void render_ppm(const char* path){
    FILE* fp = fopen(path, "wb");
    if(fp == NULL){
        fprintf(stderr, "Could not open file %s, cause: %s\n", path, strerror(errno));
        exit(1);
    }

    fprintf(fp, "P6\n%d %d 255\n", WIDTH, HEIGHT);
       for(size_t x = 0; x < WIDTH; x++){
        for(size_t y = 0; y < HEIGHT; y++){
            Pixel32 pixel = image[x][y];
            // pixel = 0x0000FF
            // pixel = 0xBBGGRR

            uint8_t colors[3] = {
                (pixel&0x0000FF) >> 8*0, // 0xBBGGRR & 0x0000FF = 0x0000RR >> 0B = 0x0000RR
                (pixel&0x00FF00) >> 8*1, // 0xBBGGRR & 0x00FF00 = 0x00GG00 >> 1B = 0x0000GG 
                (pixel&0xFF0000) >> 8*2, // 0xBBGGRR & 0xFF0000 = 0xBB0000 >> 2B = 0x0000BB 
            };
            fwrite(colors, sizeof(colors), 1, fp); 
            assert(!ferror(fp));
        }
    }

    int code = fclose(fp);
    assert(code == 0);

}

void draw_bg(Pixel32 color){
    for(size_t x = 0; x < WIDTH; x++){
        for(size_t y = 0; y < HEIGHT; y++){
            image[x][y] = color;
        }
    }
}


void generate_seeds(void){
    for(size_t i = 0; i < SEEDS_COUNT; i++){
        seeds[i].x = rand()%WIDTH;
        seeds[i].y = rand()%HEIGHT; // esto desconcha los circulos creo
    }
}

void draw_voronoi(void){

    for(size_t x = 0; x < WIDTH; x++){
        for(size_t y = 0; y < HEIGHT; y++){
            int j = 0;
            for(size_t i = 1; i < SEEDS_COUNT; i++){
                if(sqr_dist(x, y, seeds[i].x, seeds[i].y) < sqr_dist(x, y, seeds[j].x, seeds[j].y)){
                    j = i;
                }
                image[x][y] = palette[j%palette_count];
            }

        }
    }

}

void fill_circle(int cx, int cy, int rad, Pixel32 color){

    int x0 = cx - rad;
    int y0 = cy - rad;
    int xn = cx + rad;
    int yn = cy + rad;

    for(size_t x = x0; x <= xn; x++){
        if(0 <= x && x < WIDTH){
            for(size_t y = y0; y <= yn; y++){
                if(0 <= y && y < HEIGHT){
                    if(sqr_dist(cx, cy, x, y) < rad * rad){ // contorno de los circulos
                        image[x][y] = color;
                    }
                }
            }
        }
    }
}

void draw_seed_marks(Pixel32 color){
    for(size_t i = 0; i < SEEDS_COUNT; i++)
        fill_circle(seeds[i].x, seeds[i].y, SEED_RAD, color);
}


int main(void){
    
    Pixel32 color = BACKGROUND_COLOR;

    generate_seeds();

    draw_voronoi();
    draw_seed_marks(color);

    render_ppm(OUT_FILE_PATH);

    return 0;

}
