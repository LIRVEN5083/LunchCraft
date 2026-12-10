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
        src/QtInit.h
        src/QtInit.cpp
        src/interface.h
        src/interface.cpp
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

if(WIN32)
    set(EXT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/external")

    list(APPEND CMAKE_PREFIX_PATH "${EXT_DIR}/Qt")
    find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

    target_link_libraries(${PROJECT_NAME} PRIVATE
            Qt6::Widgets
            Qt6::Sql
    )

    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE FALSE)

    set(QT_WIN_DLLS
            "${EXT_DIR}/Qt/bin/Qt6Core.dll"
            "${EXT_DIR}/Qt/bin/Qt6Gui.dll"
            "${EXT_DIR}/Qt/bin/Qt6Widgets.dll"
            "${EXT_DIR}/Qt/bin/Qt6Sql.dll"
            "${EXT_DIR}/Qt/bin/libgcc_s_seh-1.dll"
            "${EXT_DIR}/Qt/bin/libstdc++-6.dll"
            "${EXT_DIR}/Qt/bin/libwinpthread-1.dll"
    )

    foreach(DLL_FILE ${QT_WIN_DLLS})
        if(EXISTS "${DLL_FILE}")
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${DLL_FILE}"
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
            )
        endif()
    endforeach()

    file(GLOB POSTGRE_DLLS
            "${EXT_DIR}/Postgre/*.dll"
            "${EXT_DIR}/Postgre/bin/*.dll"
    )

    if(POSTGRE_DLLS)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${POSTGRE_DLLS}
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
                COMMENT "Копирование DLL библиотек PostgreSQL..."
        )
    endif()

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${EXT_DIR}/Qt/plugins/platforms/qwindows.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms/"
    )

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
