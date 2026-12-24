QT += widgets multimedia
CONFIG += c++17 release
CONFIG -= debug_and_release debug
INCLUDEPATH += $$PWD/src
HEADERS += $$files($$PWD/src/*.h)
SOURCES += $$files($$PWD/src/*.cpp)
RESOURCES += $$PWD/assets.qrc
