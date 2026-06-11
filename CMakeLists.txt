cmake_minimum_required(VERSION 3.26)
project(ShortcutLinkedListProject C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(ShortcutLinkedListProject
        main.c
        linked_list.c
        shortcut_linked_list.c
        correctness_test.c
        performance_test.c
        random_data_generator.c
        data_loader.c
        result_writer.c
)

target_compile_definitions(ShortcutLinkedListProject PRIVATE
        PROJECT_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)
