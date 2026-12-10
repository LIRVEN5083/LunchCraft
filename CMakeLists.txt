cmake_minimum_required(VERSION 3.21)

set(APP_NAME "LunchCraft")
project(${APP_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(PROJECT_SOURCES
        src/main.cpp
        src/core.h
        src/Models.h
        src/DatabaseManager.h
        src/DatabaseManager.cpp
        src/initBD.h
        src/initBD.cpp
        src/Qtinit.h
        src/Qtinit.cpp
        src/interface.h
        src/interface.cpp
)

# Если добавишь файл ресурсов (для init.sql или иконок), раскомментируй строку ниже:
# list(APPEND PROJECT_SOURCES src/resources.qrc)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# Под Windows используем локальный Qt из src/external/Qt
if(WIN32)
    set(EXT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/external")

    list(APPEND CMAKE_PREFIX_PATH "${EXT_DIR}/Qt")
    find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

    target_link_libraries(${PROJECT_NAME} PRIVATE
            Qt6::Widgets
            Qt6::Sql
    )

    # Скрываем консоль Windows (на время отладки БД можно закомментировать, чтобы видеть qDebug)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)

    # Список DLL для копирования к .exe (Qt + MinGW + клиент PostgreSQL)
    set(WIN_DLLS
            "${EXT_DIR}/Qt/bin/Qt6Core.dll"
            "${EXT_DIR}/Qt/bin/Qt6Gui.dll"
            "${EXT_DIR}/Qt/bin/Qt6Widgets.dll"
            "${EXT_DIR}/Qt/bin/Qt6Sql.dll"
            "${EXT_DIR}/Qt/bin/libgcc_s_seh-1.dll"
            "${EXT_DIR}/Qt/bin/libstdc++-6.dll"
            "${EXT_DIR}/Qt/bin/libwinpthread-1.dll"
            # Клиентские библиотеки PostgreSQL (положи их в src/external/Qt/bin/)
            "${EXT_DIR}/Qt/bin/libpq.dll"
            "${EXT_DIR}/Qt/bin/libcrypto-3-x64.dll"
            "${EXT_DIR}/Qt/bin/libssl-3-x64.dll"
            "${EXT_DIR}/Qt/bin/libintl-9.dll"
            "${EXT_DIR}/Qt/bin/libiconv-2.dll"
    )

    foreach(DLL_FILE ${WIN_DLLS})
        if(EXISTS "${DLL_FILE}")
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${DLL_FILE}"
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
            )
        endif()
    endforeach()

    # Копируем плагин платформы platforms/qwindows.dll
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${EXT_DIR}/Qt/plugins/platforms/qwindows.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms/"
    )

    # Копируем драйвер PostgreSQL sqldrivers/qsqlpsql.dll
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${PROJECT_NAME}>/sqldrivers"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${EXT_DIR}/Qt/plugins/sqldrivers/qsqlpsql.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/sqldrivers/"
    )

# Под Linux (Rocky Linux 9) берем системные библиотеки
elseif(UNIX)
    find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

    target_link_libraries(${PROJECT_NAME} PRIVATE
            Qt6::Widgets
            Qt6::Sql
    )
endif()
