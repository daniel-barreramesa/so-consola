# comp:
# 	g++ src/main.cc \
# 		external/raylib/raylib/src/rcore.c \
# 		external/raylib/raylib/src/rshapes.c \
# 		external/raylib/raylib/src/rtextures.c \
# 		external/raylib/raylib/src/rtext.c \
# 		external/raylib/raylib/src/rmodels.c \
# 		external/raylib/raylib/src/raudio.c \
# 		-Iexternal/raylib/raylib/src -DPLATFORM_DESKTOP \
# 		-lGL -lm -lpthread -ldl -lrt -lX11 -o juego
# 	./juego

ROOT       := ..
RAYLIB_SRC := $(ROOT)/external/raylib/raylib/src
GLFW_SRC   := $(RAYLIB_SRC)/external/glfw/src
GLFW_INC   := $(RAYLIB_SRC)/external/glfw/include

# Buscar todos los archivos C++ dentro de src y sus subcarpetas
CPP_FILES := $(shell find $(ROOT)/src -type f \( -name "*.cc" -o -name "*.cpp" \))

RL_OBJS    := rcore.o rshapes.o rtextures.o rtext.o rmodels.o raudio.o

GLFW_FILES := \
	init.c window.c input.c monitor.c context.c \
	egl_context.c osmesa_context.c vulkan.c platform.c \
	null_init.c null_monitor.c null_window.c null_joystick.c \
	posix_module.c posix_poll.c posix_thread.c posix_time.c \
	linux_joystick.c x11_init.c x11_monitor.c x11_window.c \
	glx_context.c xkb_unicode.c

GLFW_OBJS := $(addprefix glfw_, $(GLFW_FILES:.c=.o))

# Generar nombres de objetos para los archivos C++
CPP_OBJS := $(patsubst $(ROOT)/src/%.cc, obj/%.o, $(filter %.cc,$(CPP_FILES))) \
            $(patsubst $(ROOT)/src/%.cpp, obj/%.o, $(filter %.cpp,$(CPP_FILES)))

comp: $(RL_OBJS) $(GLFW_OBJS) $(CPP_OBJS)
	g++ $(CPP_OBJS) $(RL_OBJS) $(GLFW_OBJS) \
		-I$(RAYLIB_SRC) -I$(GLFW_INC) -DPLATFORM_DESKTOP -D_GLFW_X11 \
		-lGL -lm -lpthread -ldl -lrt -lX11 -o juego
	./juego

# Crear objetos de C++
obj/%.o: $(ROOT)/src/%.cc
	mkdir -p $(dir $@)
	g++ -c $< -o $@ -I$(RAYLIB_SRC) -I$(GLFW_INC)

obj/%.o: $(ROOT)/src/%.cpp
	mkdir -p $(dir $@)
	g++ -c $< -o $@ -I$(RAYLIB_SRC) -I$(GLFW_INC)

%.o: $(RAYLIB_SRC)/%.c
	gcc -c $< -o $@ -I$(RAYLIB_SRC) -I$(GLFW_INC) -DPLATFORM_DESKTOP -D_GLFW_X11

glfw_%.o: $(GLFW_SRC)/%.c
	gcc -c $< -o $@ -I$(GLFW_SRC) -I$(GLFW_INC) -D_GLFW_X11

clean:
	rm -rf $(RL_OBJS) $(GLFW_OBJS) obj juego