// #define GLM_FORCE_MESSAGES
#include "mainloop.h"

#include <engine/elog.h>
#include <engine/app.h>
#include <engine/backends/graphics/opengl_backend.h>

#include <glad/gl.h>
#include <glad/egl.h>
#include <GLFW/glfw3.h>

#include <backward.hpp>

#include <ktx.h>

#include <iostream>
#include <memory>
#include <stdexcept>


#include "imgui_impl_glfw.h"

namespace backward {

    backward::SignalHandling sh;

} // namespace backward

ELOG_DECLARE_LOGGING_CATEGORY(cEngineWindowing, "engine.windowing.glfw")

class GlfwWindow : public Window {

    public:
        ENGINE_PFNGLGETPROCADDRESS* getProcAdress() override {
            return (ENGINE_PFNGLGETPROCADDRESS*)&glfwGetProcAddress;
        }
        float deltatime() override { return m_deltaTime; }

        void update() override {
            ImGuiIO& io = ImGui::GetIO(); (void)io;
            if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
            {
                GLFWwindow* backup_current_context = glfwGetCurrentContext();
                ImGui::UpdatePlatformWindows();
                ImGui::RenderPlatformWindowsDefault();
                glfwMakeContextCurrent(backup_current_context);
            }
            glfwSwapBuffers(m_window);
            float currentFrame = glfwGetTime();
            m_deltaTime = currentFrame - m_lastFrame;
            m_lastFrame = currentFrame;
        }

        void begin_frame() override {
            // Poll and handle events (inputs, window resize, etc.)
            // You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to tell if dear imgui wants to use your inputs.
            // - When io.WantCaptureMouse is true, do not dispatch mouse input data to your main application, or clear/overwrite your copy of the mouse data.
            // - When io.WantCaptureKeyboard is true, do not dispatch keyboard input data to your main application, or clear/overwrite your copy of the keyboard data.
            // Generally you may always pass all inputs to dear imgui, and hide them from your application based on those two flags.
            glfwPollEvents();
            if (glfwGetWindowAttrib(m_window, GLFW_ICONIFIED) != 0)
            {
                ImGui_ImplGlfw_Sleep(10);
            }
            ImGui_ImplGlfw_NewFrame();
        }

        ~GlfwWindow() override {}
        bool window_should_close() const override { return glfwWindowShouldClose(m_window); }

        void close_window() override {
            ImGui_ImplGlfw_Shutdown();
            glfwDestroyWindow(m_window);
        }

        bool is_open() override {
            int visible = glfwGetWindowAttrib(m_window, GLFW_VISIBLE);
            if (visible == GLFW_TRUE) {
                return true;
            } else if (visible == GLFW_FALSE) {
                return false;
            }
            return false;
        }

        void create(int width, int height, const std::string& title) override {
            if (!glfwInit()) {
                const char* description;
                glfwGetError(&description);
                std::println(elogCDebug(cEngineWindowing), "Failed to create GLFW window: {}", description);
                throw std::runtime_error("Failed to initialize GLFW");
            }
            m_height = height;
            m_width = width;
            m_title = title;
            set_window_hints();

            m_window = glfwCreateWindow(m_width, m_height, m_title.c_str(), nullptr, nullptr);
            if (!m_window) {
                const char* description;
                glfwGetError(&description);
                std::println(elogCDebug(cEngineWindowing), "Failed to create GLFW window: {}", description);
                glfwTerminate();
                throw std::runtime_error("Failed to create GLFW window");
            }
            glfwMakeContextCurrent(m_window);

            if (!check_extensions()) {
                glfwSetWindowShouldClose(m_window, GLFW_TRUE);
                glfwTerminate();
                std::println(std::cerr, "GPU does not support required extensions");
                exit(EXIT_FAILURE);
            }

            ImGui_ImplGlfw_InitForOpenGL(m_window, true);

            glViewport(0, 0, m_width, m_height);
        }


        }
        GLFWwindow* m_window;
};

// GLFWwindow* setup_window() {
//     if (!glfwInit()) {
//         const char* description;
//         glfwGetError(&description);
//         std::cerr << "Failed to create GLFW window " << description << std::endl;
//         throw std::runtime_error("Failed to initialize GLFW");
//     }
//
//     set_window_hints();
//
//     GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Hello World!", nullptr, nullptr);
//     if (!window) {
//         const char* description;
//         glfwGetError(&description);
//         std::cerr << "Failed to create GLFW window " << description << std::endl;
//         glfwTerminate();
//         throw std::runtime_error("Failed to create GLFW window");
//     }
//     glfwMakeContextCurrent(window);
//
//     if (!check_extensions()) {
//         glfwSetWindowShouldClose(window, GLFW_TRUE);
//         glfwTerminate();
//         std::println(std::cerr, "GPU does not support required extensions");
//         exit(EXIT_FAILURE);
//     }
//
//     glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
//     return window;
// }

// void init_glew() {
//     if (const GLenum error = glewInit(); error != GLEW_OK) {
//         std::cerr << "Error: " << glewGetErrorString(error) << std::endl;
//         glfwTerminate();
//         throw std::runtime_error("Failed to initialize GLEW");
//     }
// }

int main() {
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // Enable Docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;       // Enable Multi-Viewport / Platform Windows
    MyApp app;
    app.set_name("mygame");
    app.setup_window(std::make_unique<GlfwWindow>());
    app.setup_graphics_backend(std::make_unique<backend::graphics::OpenglBackend>());

    app.setup();


    app.run();

    // GLFWwindow* window = setup_window();
    // init_glew();
    // ktxLoadOpenGL(nullptr);
    //
    // run(window);
    //
    // glfwTerminate();
    return 0;
}
