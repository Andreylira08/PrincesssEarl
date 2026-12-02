#pragma once

struct SDL_Window;
struct SDL_Renderer;

class Window {
public:
    ~Window();

    bool init(const char* title, int logicalW, int logicalH);
    void beginFrame();
    void endFrame();

    SDL_Renderer* renderer() const { return m_renderer; }
    float dpiScale()         const { return m_dpiScale; }

private:
    SDL_Window*   m_window      = nullptr;
    SDL_Renderer* m_renderer    = nullptr;
    float         m_dpiScale    = 1.f;
    bool          m_initialized = false;
};
