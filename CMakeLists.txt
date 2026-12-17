cmake_minimum_required(VERSION 3.19)
project(Q4 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Xml)

qt_standard_project_setup()

qt_add_executable(Q4
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    Shape.h
    Shape1Property.h
    Shape2Property.h
    Circle.h
    Square.h
    Ellipse.h
    Rectangle.h
    ShapeList.h
    Shapes.xml
    ShapeMemento.h

)

target_link_libraries(Q4
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Xml
)

install(TARGETS Q4
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Q4
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

configure_file(${CMAKE_SOURCE_DIR}/Shapes.xml
    ${CMAKE_BINARY_DIR}/Shapes.xml
    COPYONLY)
