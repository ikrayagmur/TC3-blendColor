#include <stdio.h>
#include <stdlib.h>
#include <GLES2/gl2.h>
#include <GLFW/glfw3.h>

/* Geometri - 2D kare (iki üçgen) */
static const GLfloat vertices[] = {
    -0.5f, -0.5f,  // 0
     0.5f, -0.5f,  // 1
     0.5f,  0.5f,  // 2
    -0.5f,  0.5f   // 3
};
/* ES 2.0'da GL_UNSIGNED_INT yok, o yüzden GLushort kullanıyoruz */
static const GLushort indices[] = { 0, 1, 2,  2, 3, 0 };

/* Shaders */
static const char* VS_SRC =
    "attribute vec2 aPos;\n"
    "void main(){\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "}\n";

static const char* FS_SRC =
    "precision mediump float;\n"
    "uniform vec4 uColor;\n"
    "void main(){\n"
    "  gl_FragColor = uColor;\n"
    "}\n";

/* Yardımcılar */
static void framebuffer_size_callback(GLFWwindow* w, int width, int height){
    glViewport(0, 0, width, height);
}

static GLuint compile_shader(GLenum type, const char* src){
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if(!ok){
        char log[512];
        glGetShaderInfoLog(s, 512, NULL, log);
        fprintf(stderr, "Shader derleme hatasi: %s\n", log);
        exit(-1);
    }
    return s;
}

static GLuint make_program(const char* vs_src, const char* fs_src){
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vs_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, fs_src);
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    GLint ok = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if(!ok){
        char log[512];
        glGetProgramInfoLog(prog, 512, NULL, log);
        fprintf(stderr, "Program link hatasi: %s\n", log);
        exit(-1);
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

/* OpenGL ES 2.0 bağlamı */
static void init(GLFWwindow** window){
    if(!glfwInit()){
        fprintf(stderr, "GLFW baslatilamadi.\n");
        exit(-1);
    }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    *window = glfwCreateWindow(800, 600, "glBlendColor - TC3 Test", NULL, NULL);
    if(!*window){
        fprintf(stderr, "GLFW penceresi olusturulamadi.\n");
        glfwTerminate();
        exit(-1);
    }
    glfwMakeContextCurrent(*window);
    glfwSetFramebufferSizeCallback(*window, framebuffer_size_callback);
    framebuffer_size_callback(*window, 800, 600);

    printf("OpenGL baglami hazir.\n");
}

int main(void){
    GLFWwindow* window = NULL;
    init(&window);

    /* Shader program */
    GLuint prog = make_program(VS_SRC, FS_SRC);
    glUseProgram(prog);

    /* Shader değişken konumları */
    GLint aPos   = glGetAttribLocation(prog, "aPos");
    GLint uColor = glGetUniformLocation(prog, "uColor");
    if(aPos < 0 || uColor < 0){
        fprintf(stderr, "Shader degiskenleri bulunamadi.\n");
        return -1;
    }

    /* Blend ayarı: kaynak alfa ile karışım */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    /* Arka plan siyah */
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    while(!glfwWindowShouldClose(window)){
        glClear(GL_COLOR_BUFFER_BIT);

        /* Alfa 0.5 olan yarı saydam kırmızı kare */
        glUniform4f(uColor, 1.0f, 0.0f, 0.0f, 0.5f);

        /* ES 2.0'da VBO şart değil; client memory kullanılabilir */
        glEnableVertexAttribArray(aPos);
        glVertexAttribPointer(aPos, 2, GL_FLOAT, GL_FALSE, 0, vertices);

        /* Indeksler GL_UNSIGNED_SHORT olarak çizilir */
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);

        glDisableVertexAttribArray(aPos);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}