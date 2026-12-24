#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include "SDL.h" // sudo apt-get install libsdl2-dev
#include "simulator.h"

// Entry point
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: ./run <circuit_file>" << std::endl;
        return 1;
    }

    // Load the circuit file
    Simulator sim;
    auto loadStart = std::chrono::steady_clock::now();
    if (!sim.load(argv[1])) {
        return 1;
    }
    std::chrono::duration<double> loadTime = std::chrono::steady_clock::now() - loadStart;
    std::cout << "Loaded circuit in " << loadTime.count() << " s" << std::endl;

    // Create a window, with the screen as a texture so that it can all be drawn at once
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cout << "ERROR: Could not start SDL: " << SDL_GetError() << std::endl;
        return 1;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    SDL_Window* window = SDL_CreateWindow("Quandoom", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 1280, 720, SDL_WINDOW_RESIZABLE);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, sim.screenWidth, sim.screenHeight);
    if (window == NULL || renderer == NULL || texture == NULL) {
        std::cout << "ERROR: Could not create the window: " << SDL_GetError() << std::endl;
        return 1;
    }
    SDL_RenderSetLogicalSize(renderer, sim.screenWidth, sim.screenHeight);
    std::vector<Uint32> pixels(sim.screenWidth * sim.screenHeight);

    // The first qubits are the inputs, in this order
    const Uint8* keystates = SDL_GetKeyboardState(NULL);
    const std::vector<int> keys = {SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_UP,
                                   SDL_SCANCODE_DOWN, SDL_SCANCODE_SPACE, SDL_SCANCODE_LALT,
                                   SDL_SCANCODE_LCTRL, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3};

    // The main game loop
    std::vector<uint8_t> state(sim.totalQubits, 0);
    std::mt19937 rng(std::random_device{}());
    bool quit = false;
    while (!quit) {
        auto frameStart = std::chrono::steady_clock::now();

        // Run the circuit
        long numGates = sim.runFrame(state, [&](){return rng() & 1;});
        std::chrono::duration<double, std::micro> micros = std::chrono::steady_clock::now() - frameStart;
        std::cout << long(micros.count()) << " us to run circuit = " << 1.0e6 / micros.count() << " fps, ";
        std::cout << numGates << " gates over " << sim.numCores << " cores\n";

        // Output the state to the screen
        for (size_t i = 0; i < pixels.size(); i++) {
            pixels[i] = state[sim.nonScreenQubits + i] ? 0xFFFFFFFF : 0xFF000000;
        }
        SDL_UpdateTexture(texture, NULL, pixels.data(), sim.screenWidth * sizeof(Uint32));
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);

        // Framerate limiter: 20 fps = 1 frame / 50 milliseconds
        int millis = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - frameStart).count();
        if (millis < 50) {
            SDL_Delay(50 - millis);
        }

        // Adjust the state based on the keyboard inputs
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }
        for (size_t i = 0; i < keys.size(); i++) {
            state[i] = keystates[keys[i]];
        }

    }

    // Quit the game
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;

}
