# Parser and input-validation tests.  They need neither Maple nor a display.
#
#   qmake ../tests/tests.pro [CONFIG+=sanitize] && make && ./p4tests
#
# Not part of P4.pro on purpose: the release build does not depend on QtTest.

include(../P4.pri)

TEMPLATE = app
TARGET = p4tests
QT += gui widgets printsupport testlib
CONFIG += qt c++17 console testcase
CONFIG -= app_bundle
DEFINES += P4_NO_MAIN
DEFINES += TEST_DATA=\\\"$$PWD/data\\\"
DEFINES += TEST_INP=\\\"$$PWD/data_inp\\\"

P4SRC = $$PWD/../src-gui/p4
INCLUDEPATH += $$P4SRC $$PWD/../src-gui
HEADERS += $$files($$P4SRC/*.h)
SOURCES += $$files($$P4SRC/*.cpp) tst_p4.cpp
# leftovers of an in-source build of the application, which would be linked twice
HEADERS -= $$files($$P4SRC/moc_*.h)
SOURCES -= $$files($$P4SRC/moc_*.cpp) $$files($$P4SRC/qrc_*.cpp)
RESOURCES += $$P4SRC/p4maple.qrc $$P4SRC/p4help.qrc
LIBS += $$GMP_LIBS

sanitize {
    DEFINES += _GLIBCXX_ASSERTIONS
    win32 {
        # MinGW ships no sanitizer runtime: trap instead of reporting
        QMAKE_CXXFLAGS += -fsanitize=undefined -fsanitize-undefined-trap-on-error
    } else {
        QMAKE_CXXFLAGS += -fsanitize=address,undefined -fno-sanitize-recover=all
        QMAKE_LFLAGS += -fsanitize=address,undefined
    }
}
