#include <SDL2/SDL.h>
#include <iostream>
#include <cmath>
#include "chip8.h"

const int SCREEN_WIDTH = 64;
const int SCREEN_HEIGHT = 32;
const int SCALE_FACTOR = 10;
const int CYCLE_RATE = 700;  // Hz
const int TIMER_RATE = 60;   // Hz (CHIP-8 timers run at 60 Hz)

// Audio parameters
const int SAMPLE_RATE = 44100;
const int AMPLITUDE = 28000;
const int FREQUENCY = 440;  // A4 note for beep

// Audio callback function
void audioCallback(void* userdata, Uint8* stream, int len) {
    static double phase = 0.0;
    Sint16* buffer = (Sint16*)stream;
    int samples = len / 2;

    for (int i = 0; i < samples; ++i) {
        buffer[i] = (Sint16)(AMPLITUDE * sin(phase));
        phase += 2.0 * M_PI * FREQUENCY / SAMPLE_RATE;
        if (phase >= 2.0 * M_PI) {
            phase -= 2.0 * M_PI;
        }
    }
}

// Map SDL key to CHIP-8 keypad index
// CHIP-8 keypad:      Keyboard mapping:
// 1 2 3 C             1 2 3 4
// 4 5 6 D             Q W E R
// 7 8 9 E             A S D F
// A 0 B F             Z X C V
int getKeyIndex(SDL_Keycode key) {
    switch (key) {
        case SDLK_1: return 0x1;
        case SDLK_2: return 0x2;
        case SDLK_3: return 0x3;
        case SDLK_4: return 0xC;
        case SDLK_q: return 0x4;
        case SDLK_w: return 0x5;
        case SDLK_e: return 0x6;
        case SDLK_r: return 0xD;
        case SDLK_a: return 0x7;
        case SDLK_s: return 0x8;
        case SDLK_d: return 0x9;
        case SDLK_f: return 0xE;
        case SDLK_z: return 0xA;
        case SDLK_x: return 0x0;
        case SDLK_c: return 0xB;
        case SDLK_v: return 0xF;
        default: return -1;
    }
}

int main(int argc, char* argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Create window (with drag-and-drop support)
    SDL_Window* window = SDL_CreateWindow(
        "CHIP-8 Emulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH * SCALE_FACTOR,
        SCREEN_HEIGHT * SCALE_FACTOR,
        SDL_WINDOW_SHOWN
    );
    
    // Enable drag-and-drop
    SDL_EventState(SDL_DROPFILE, SDL_ENABLE);

    if (window == nullptr) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // Create renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Create texture for rendering
    SDL_Texture* texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    );

    if (texture == nullptr) {
        std::cerr << "Texture could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Set up audio
    SDL_AudioSpec audioSpec;
    SDL_zero(audioSpec);
    audioSpec.freq = SAMPLE_RATE;
    audioSpec.format = AUDIO_S16SYS;
    audioSpec.channels = 1;
    audioSpec.samples = 2048;
    audioSpec.callback = audioCallback;

    SDL_AudioDeviceID audioDevice = SDL_OpenAudioDevice(nullptr, 0, &audioSpec, nullptr, 0);
    if (audioDevice == 0) {
        std::cerr << "Failed to open audio device! SDL_Error: " << SDL_GetError() << std::endl;
    }

    // Create CHIP-8 instance
    Chip8 chip8;

    // Load ROM from command-line argument if provided
    if (argc > 1) {
        chip8.loadROM(argv[1]);
    } else {
        std::cout << "CHIP-8 Emulator" << std::endl;
        std::cout << "Usage: " << argv[0] << " <ROM file>" << std::endl;
        std::cout << "Or drag and drop a .ch8 file onto the window" << std::endl;
    }

    // Timing variables
    const double cycleDelay = 1000.0 / CYCLE_RATE;  // ms per cycle
    const double timerDelay = 1000.0 / TIMER_RATE;  // ms per timer tick
    double lastCycleTime = SDL_GetTicks();
    double lastTimerTime = SDL_GetTicks();

    // Main loop flag
    bool quit = false;
    SDL_Event e;

    // Main loop
    while (!quit) {
        // Handle events
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
            else if (e.type == SDL_KEYDOWN) {
                int key = getKeyIndex(e.key.keysym.sym);
                if (key != -1) {
                    chip8.keypad[key] = 1;
                }
            }
            else if (e.type == SDL_KEYUP) {
                int key = getKeyIndex(e.key.keysym.sym);
                if (key != -1) {
                    chip8.keypad[key] = 0;
                }
            }
            else if (e.type == SDL_DROPFILE) {
                // Handle drag-and-drop
                char* droppedFile = e.drop.file;
                std::cout << "Loading ROM from drag-and-drop: " << droppedFile << std::endl;
                
                // Reset CHIP-8 state
                chip8 = Chip8();
                
                // Load the new ROM
                chip8.loadROM(droppedFile);
                
                // Free the dropped file path
                SDL_free(droppedFile);
            }
        }

        double currentTime = SDL_GetTicks();

        // Run CPU cycles at ~700 Hz
        double cycleDelta = currentTime - lastCycleTime;
        if (cycleDelta >= cycleDelay) {
            lastCycleTime = currentTime;
            chip8.cycle();
        }

        // Update timers at 60 Hz
        double timerDelta = currentTime - lastTimerTime;
        if (timerDelta >= timerDelay) {
            lastTimerTime = currentTime;

            // Decrement delay timer
            if (chip8.delayTimer > 0) {
                --chip8.delayTimer;
            }

            // Decrement sound timer
            if (chip8.soundTimer > 0) {
                --chip8.soundTimer;
            }
        }

        // Play beep if sound timer is active
        if (chip8.soundTimer > 0) {
            SDL_PauseAudioDevice(audioDevice, 0);  // Unpause (play)
        } else {
            SDL_PauseAudioDevice(audioDevice, 1);  // Pause (stop)
        }

        // Clear screen with black color
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Update texture with video buffer
        SDL_UpdateTexture(texture, nullptr, chip8.video, SCREEN_WIDTH * sizeof(uint32_t));

        // Render texture to screen (scaled)
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);

        // Update screen
        SDL_RenderPresent(renderer);
    }

    // Clean up
    SDL_CloseAudioDevice(audioDevice);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

