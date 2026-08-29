#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifdef _WIN32
    #include <windows.h>
    #define sleep_ms(x) Sleep(x)
    #define clear_screen() system("cls")
#else
    #include <unistd.h>
    #define sleep_ms(x) usleep((x) * 1000)
    #define clear_screen() printf("\033[H\033[J")
#endif

#define WIDTH 80
#define HEIGHT 40
#define PI 3.14159265358979323846

// Global buffers for rendering screen and depth
char screenBuffer[WIDTH * HEIGHT];
float zBuffer[WIDTH * HEIGHT];

// Projects and plots a 3D mathematical point into the 2D terminal grid
void plot3DPoint(float x, float y, float z, float rotX, float rotY, char shade) {
    // 1. Apply 3D Rotation Matrices (Y-axis and X-axis rotation)
    float cosX = cos(rotX), sinX = sin(rotX);
    float cosY = cos(rotY), sinY = sin(rotY);

    // Rotate Y
    float x1 = x * cosY + z * sinY;
    float y1 = y;
    float z1 = -x * sinY + z * cosY;

    // Rotate X
    float x2 = x1;
    float y2 = y1 * cosX - z1 * sinX;
    float z2 = y1 * sinX + z1 * cosX;

    // Camera offset: Move object forward into the scene view
    float distance = 5.0f;
    float ooz = 1.0f / (z2 + distance); 

    // 2. Perspective Projection Math
    int screenX = (int)(WIDTH / 2 + (x2 * 45.0f * ooz * 2.0f)); // Multiply by 2 to balance terminal font aspect ratio
    int screenY = (int)(HEIGHT / 2 + (y2 * 45.0f * ooz));

    // 3. Render and Z-Buffer Depth Check
    if (screenX >= 0 && screenX < WIDTH && screenY >= 0 && screenY < HEIGHT) {
        int index = screenX + screenY * WIDTH;
        if (ooz > zBuffer[index]) { // Overlap check: If this point is closer than what was previously drawn
            zBuffer[index] = ooz;
            screenBuffer[index] = shade;
        }
    }
}

int main() {
    float runTime = 0.0f;

    while (1) {
        // Reset frame buffers
        memset(screenBuffer, ' ', sizeof(screenBuffer));
        memset(zBuffer, 0, sizeof(zBuffer));

        // Global automatic rotation vectors driven by math
        float rotX = sin(runTime * 0.5f) * 0.4f; 
        float rotY = runTime * 0.8f;            

        // --- MATH GENERATION: Procedural 3D Dragon Structure ---
        
        // 1. Generate Spine & Tail (using a 3D Serpentine Sine curve)
        for (float u = 0; u < 12.0f; u += 0.05f) {
            float wave = sin(u * 1.5f - runTime * 4.0f) * 0.2f;
            float x = wave;
            float y = cos(u * 0.5f) * 0.1f + (u * 0.05f) - 0.3f;
            float z = (u * 0.3f) - 1.8f;
            
            char jointShade = (u < 1.0f) ? '@' : 'o'; // '@' for head, 'o' for body scales
            plot3DPoint(x, y, z, rotX, rotY, jointShade);

            // 2. Generate Head Features (Horns & Whiskers) at the tip (u = 0)
            if (u < 0.2f) {
                plot3DPoint(x + 0.15f, y - 0.15f, z - 0.1f, rotX, rotY, '^'); // Left Horn
                plot3DPoint(x - 0.15f, y - 0.15f, z - 0.1f, rotX, rotY, '^'); // Right Horn
            }

            // 3. Generate Flapping 3D Wings (Branching outward from the chest area)
            if (u >= 2.0f && u <= 4.5f) {
                // Calculate flap cycles using a dynamic sine wave over time
                float flapFactor = sin(runTime * 6.0f - u) * 0.5f; 

                // Generate Left & Right Wing Span layers
                for (float span = 0.05f; span < 1.8f; span += 0.08f) {
                    float wingY = y - (span * flapFactor);
                    float wingZ = z - (span * 0.2f); // Sweep wings slightly backward

                    plot3DPoint(x - span, wingY, wingZ, rotX, rotY, '='); // Left Wing
                    plot3DPoint(x + span, wingY, wingZ, rotX, rotY, '='); // Right Wing
                }
            }
        }

        // --- RENDER FRAME ---
        clear_screen();
        printf("=== Mathematical 3D ASCII Dragon (Running in Pure C) ===\n");
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                putchar(screenBuffer[x + y * WIDTH]);
            }
            putchar('\n');
        }

        runTime += 0.05f; // Step animation clock
        sleep_ms(30);     // Cap framework at ~30 FPS
    }

    return 0;
}
