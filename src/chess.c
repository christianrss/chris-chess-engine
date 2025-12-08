#include "chess.h"
#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>
#include "types.h"

SDL_Window* sdl_window;
SDL_GLContext sdl_gl_context;

static opengl_shader shader;

static void sdl_assert_msg(bool8 cond, const char* errmsg) {
    if (!cond) {
        printf("%s | SDL_Error: %s\n", errmsg, SDL_GetError());
        exit(exit_failure);
    }
}

void sdl_setup_window(const char* label) {

    sdl_assert_msg(SDL_Init(SDL_INIT_EVERYTHING) == 0, "Failed to initialize SDL");
    sdl_assert_msg(SDL_GL_LoadLibrary(NULL) == 0, "Failed to load default OpenGL Library");

    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, true) == 0, "Hardware rendering is not supported.\n");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4) == 0, "Failed to set opengl major version.");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5) == 0, "Failed to set opengl minor version.");

    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, true) == 0, "Can not use double buffering.");
    sdl_assert_msg(SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24) == 0, "Failed to depth buffer size.");

    sdl_window = SDL_CreateWindow(label, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);

    sdl_assert_msg(sdl_window != NULL, "Failed to create SDL window.");

    sdl_gl_context = SDL_GL_CreateContext(sdl_window);
    sdl_assert_msg(sdl_gl_context != NULL, "Failed to create GL context");

    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);

    printf("OpenGL Vendor:%s\n", glGetString(GL_VENDOR));
    printf("OpenGL renderer:%s\n", glGetString(GL_RENDERER));
    printf("OpenGL version:%s\n", glGetString(GL_VERSION));

    //sdl_assert_msg(SDL_GL_SetSwapInterval(true) == 0, "Vsync not supported.");

    i32 width, height;
    SDL_GetWindowSize(sdl_window, &width, &height);
    glViewport(0, 0, width, height);

    u32 vao, vbo, ibo;

    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f,
         0.5f,  0.5f, 0.0f,
         0.5f, -0.5f, 0.0f
    };

    u32 indices[] = { 0, 1, 2, 2, 3, 0 };

    glCreateVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glCreateBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glCreateBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, NULL);
}

void application_loop() {
    SDL_Event e;
    bool8 quit = false;

    shader = opengl_shader_create("./shader/vert.glsl", "./shader/frag.glsl");
    opengl_shader_bind(shader);
    while (!quit) {
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.2f, 0.3, 0.8f, 1.0f);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
        SDL_GL_SwapWindow(sdl_window);
        while(SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
        }
    }

}

void application_terminate() {
    SDL_DestroyWindow(sdl_window);

    SDL_Quit();
}


static const char* read_shader_file(const char* path) {
    char* buffer = 0;
    long length;
    FILE* f = fopen(path, "rb");

    if (f){
        fseek(f, 0, SEEK_END);
        length = ftell(f);
        fseek(f, 0, SEEK_SET);
        buffer = calloc(length, sizeof(char));
        if (buffer){
            fread(buffer, 1, length, f);
        }
        fclose(f);
        //buffer[length - 1] = '\0';
    }
    return buffer;
}

static u32 compile_gl_shader(const char* path, GLenum type) {
    i32 compilation_success;
    char info_log[512];

    u32 shader = glCreateShader(type);

    const char* shader_source = read_shader_file(path);
    glShaderSource(shader, 1, &shader_source, NULL);
    glCompileShader(shader);

    glGetShaderiv(shader, GL_COMPILE_STATUS, &compilation_success);

    const char* shader_name = (type == GL_VERTEX_SHADER) ? "vertex" : "fragment";
    if (!compilation_success) {
        printf("%s shader failed to compile.\n", shader_name);
        glGetShaderInfoLog(shader, 512, NULL, info_log);
        printf("%s\n", info_log);
    } else {
        printf("Successfully compiled %s shader\n", shader_name);
    }
    return shader;
}

static void link_shader_program(opengl_shader* shader, u32 vertex_shader, u32 fragment_shader) {
    i32 linking_success;
    char info_log[512];
    shader->id = glCreateProgram();

    glAttachShader(shader->id, vertex_shader);
    glAttachShader(shader->id, fragment_shader);
    glLinkProgram(shader->id);

    glGetProgramiv(shader->id, GL_LINK_STATUS, &linking_success);

    if (!linking_success) {
        printf("Failed to link shader program (Program ID: %i)\n", shader->id);
        glGetProgramInfoLog(shader->id, 512, NULL, info_log);
        printf("%s\n", info_log);
    } else {
        printf("Successfully linked shader program\n");
    }

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
}

opengl_shader opengl_shader_create(const char* vertex_path, const char* fragment_path) {
    opengl_shader ret;

    u32 vertex_shader = compile_gl_shader(vertex_path, GL_VERTEX_SHADER);
    u32 fragment_shader = compile_gl_shader(fragment_path, GL_FRAGMENT_SHADER);

    link_shader_program(&ret, vertex_shader, fragment_shader);

    return ret;
}

void opengl_shader_bind(opengl_shader shader) {
    glUseProgram(shader.id);
}

void opengl_shader_unbind() {
    glUseProgram(0);
}
