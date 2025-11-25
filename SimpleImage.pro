# Qt模块配置
QT += core gui widgets printsupport concurrent
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets printsupport

# 项目基本信息
TARGET = SimpleImage
TEMPLATE = app

# C++标准 - 升级到C++14
CONFIG += c++14 warn_on link_prl

# 包含路径
INCLUDEPATH += \
    ./ \
    dialog/ \
    tools/ \
    mainwindow/

# 头文件
HEADERS += \
    dialog/aboutdialog.h \
    dialog/dialog_gaussblur.h \
    mainwindow/mainwindow.h \
    mainwindow/graphicsview.h \
    mainwindow/menu.h \
    tools/algorithm.h \
    tools/gaussblur.h \
    tools/medianfilter.h

# 源文件
SOURCES += \
    dialog/aboutdialog.cpp \
    dialog/dialog_gaussblur.cpp \
    mainwindow/mainwindow.cpp \
    mainwindow/graphicsview.cpp \
    mainwindow/menu.cpp \
    tools/algorithm.cpp \
    tools/gaussblur.cpp \
    tools/medianfilter.cpp \
    main.cpp

# UI文件
FORMS += \
    mainwindow/mainwindow.ui \
    mainwindow/menu.ui \
    dialog/aboutdialog.ui \
    dialog/gaussblurdialog.ui

# 资源文件
RESOURCES += \
    res/ImageDir.qrc

# Windows图标资源
RC_FILE = res/ico.rc

# 平台特定优化配置
win32 {
    QMAKE_CXXFLAGS += /O2
}

unix:!macx {
    QMAKE_CXXFLAGS += -O2
}

macx {
    QMAKE_CXXFLAGS += -O2
}

