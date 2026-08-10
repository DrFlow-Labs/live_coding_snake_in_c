cmake_minimum_required(VERSION 4.2)
project(live_coding_snake_in_c C)

set(CMAKE_C_STANDARD 11)

# Jogo
add_executable(live_coding_snake_in_c
        main.c
)

target_include_directories(live_coding_snake_in_c PRIVATE
        "C:/Users/Nikov/Documents/PDCurses"
)

target_link_libraries(live_coding_snake_in_c PRIVATE
        "C:/Users/Nikov/Documents/PDCurses/wincon/pdcurses.a"
)


# Teste do PDCurses
add_executable(testCurses
        testCurses.c
)

target_include_directories(testCurses PRIVATE
        "C:/Users/Nikov/Documents/PDCurses"
)

target_link_libraries(testCurses PRIVATE
        "C:/Users/Nikov/Documents/PDCurses/wincon/pdcurses.a"
)