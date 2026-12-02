#include "Window.h"
#include <SDL3/SDL.h>

Window::~Window() {
    if (m_renderer)    SDL_DestroyRenderer(m_renderer);
    if (m_window)      SDL_DestroyWindow(m_window);
    if (m_initialized) SDL_Quit();
}

bool Window::init(const char* title, int logicalW, int logicalH) {
    if (!SDL_Init(SDL_INIT_VIDEO))
        return false;
    m_initialized = true;

    m_window = SDL_CreateWindow(title, logicalW, logicalH,
                                SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (!m_window) return false;

    m_renderer = SDL_CreateRenderer(m_window, nullptr);
    if (!m_renderer) return false;

    SDL_SetRenderLogicalPresentation(m_renderer, logicalW, logicalH,
                                     SDL_LOGICAL_PRESENTATION_LETTERBOX);

    m_dpiScale = SDL_GetDisplayContentScale(SDL_GetDisplayForWindow(m_window));
    return true;
}

void Window::beginFrame() {
    SDL_SetRenderDrawColor(m_renderer, 18, 18, 28, 255);
    SDL_RenderClear(m_renderer);
}

void Window::endFrame() {
    SDL_RenderPresent(m_renderer);
}
