# ============================================
# ИНСТРУКЦИЯ ПО СБОРКЕ
# ============================================
# Первый раз (настройка)
# mkdir -p build && cd build
# cmake ..

# Каждый раз при изменении кода
# make              # собрать
# ./prog            # запустить

# Очистка и пересборка
# make clean-prog   # удалить только бинарник
# make rebuild      # пересобрать с нуля

# ============================================
# НАСТРОЙКИ ПРОЕКТА
# ============================================
cmake_minimum_required(VERSION 3.10)

project(raylib_learn C CXX)

# Генерация compile_commands.json (нужно для автодополнения в VS Code)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Стандарты языков
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Добавляем предупреждения и отладочную информацию
add_compile_options(-Wall -Wextra -g)

# ============================================
# ПОДКЛЮЧЕНИЕ RAYLIB
# ============================================
# Вариант А: если raylib установлен в системе (sudo pacman -S raylib)
find_package(raylib REQUIRED)

# Вариант Б: если хотите качать и собирать raylib автоматически через CMake,
# закомментируйте find_package выше и раскомментируйте блок ниже:
# include(FetchContent)
# set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
# FetchContent_Declare(
#     raylib
#     GIT_REPOSITORY https://github.com
#     GIT_TAG 5.5
#     GIT_SHALLOW TRUE
# )
# FetchContent_MakeAvailable(raylib)

# ============================================
# СБОРКА ИСХОДНИКОВ
# ============================================
# CONFIGURE_DEPENDS заставит CMake автоматически подхватывать новые файлы в src/
file(GLOB_RECURSE CPP_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE C_SOURCES   CONFIGURE_DEPENDS "src/*.c")

set(ALL_SOURCES ${CPP_SOURCES} ${C_SOURCES})

# Создаем исполняемый файл с именем 'prog' (совпадает с вашим launch.json)
add_executable(prog ${ALL_SOURCES})

# Подключаем папку include, чтобы код видел заголовочные файлы
target_include_directories(prog PRIVATE include)

# Подключаем raylib и стандартную математическую библиотеку C
target_link_libraries(prog PRIVATE raylib m)

# ============================================
# КАСТОМНЫЕ ЦЕЛИ (ОЧИСТКА И ПЕРЕСБОРКА)
# ============================================

# Удалить всё в папке build
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/*
    COMMENT "Очистка всех скомпилированных файлов..."
)    

# Удалить только исполняемый файл
add_custom_target(clean-prog
    COMMAND ${CMAKE_COMMAND} -E rm -f ${CMAKE_BINARY_DIR}/prog
    COMMENT "Удаление только исполняемого файла prog..."
)

# Полная пересборка проекта (очистка объектных файлов + сборка)
add_custom_target(rebuild
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Полная пересборка проекта..."
)