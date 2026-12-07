#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 800
#define NUM_RAYS 720
#define Pi 3.1415926         

typedef struct Circle
{
    double cx;
    double cy;
    double r;
} Circle;

void Draw_Circle(const Circle *C, SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColorFloat(renderer, 1.0f, 0.0f, 0.0f, 1.0f);

    int minX = (int)fmax(0, C->cx - C->r);
    int maxX = (int)fmin(WIDTH, C->cx + C->r);
    int minY = (int)fmax(0, C->cy - C->r);
    int maxY = (int)fmin(HEIGHT, C->cy + C->r);

    for (int y = minY; y < maxY; ++y) {
        for (int x = minX; x < maxX; ++x)
        {
            double dx = x - C->cx;
            double dy = y - C->cy;
            if(dx * dx + dy * dy <= C->r * C->r)
                SDL_RenderPoint(renderer, (float)x, (float)y);
        }
    }
}

void Cast_Ray_Simple(const Circle *C1, const Circle *C2, SDL_Renderer *renderer)
{
    int step = 2; 
    for(double i = 0; i < NUM_RAYS; ++i)
    {
        double angle = i * (2 * Pi / NUM_RAYS);
        double dx = cos(angle);
        double dy = sin(angle);
        double startx = C1->cx + (dx * C1->r);
        double starty = C1->cy + (dy * C1->r);
        double endx = startx;
        double endy = starty;
        for (int s = 0; s < 1500; ++s)
        {
            endx += dx * step;
            endy += dy * step;

            if (endx < 0 || endx > WIDTH || endy < 0 || endy > HEIGHT)
                break;

            double ddx = endx - C2->cx;
            double ddy = endy - C2->cy;
            if (ddx * ddx + ddy * ddy <= C2->r * C2->r) 
                break;
        }
        SDL_RenderLine(renderer, (float)startx, (float)starty, (float)endx, (float)endy); 
    }
}


int main(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        return 1;
    }

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!SDL_CreateWindowAndRenderer("Circle", WIDTH, HEIGHT, 0, &window, &renderer))
    {
        SDL_Quit();
        return 1;
    }
    Circle C1 = {300.0, 400.0, 40.0};
    Circle C2 = {650.0, 400.0, 100.0};

    bool running = true;
    bool is_clicking = false;
    SDL_Event event;
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
            if (event.button.button == SDL_BUTTON_LEFT){
                if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
                    double dx = event.button.x - C1.cx;
                    double dy = event.button.y - C1.cy;
                    if (dx * dx + dy * dy <= C1.r * C1.r) {
                        is_clicking = true; } 
                }
                if (event.type == SDL_EVENT_MOUSE_BUTTON_UP)
                    is_clicking = false;
                if (event.type == SDL_EVENT_MOUSE_MOTION && is_clicking)
                {
                    C1.cx = event.motion.x;
                    C1.cy = event.motion.y;
                }
            }
        }
        //清空背景
        SDL_SetRenderDrawColorFloat(renderer, 0.1f, 0.1f, 0.1f, 0.1f);
        SDL_RenderClear(renderer);


        Draw_Circle(&C1, renderer);
        Draw_Circle(&C2, renderer);
        SDL_SetRenderDrawColorFloat(renderer, 1.0f, 0.9f, 0.2f, 1.0f);
        Cast_Ray_Simple(&C1, &C2, renderer);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
} 
