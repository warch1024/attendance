QT       += core gui network sql multimedia multimediawidgets gui-private
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

UI_DIR=./UI

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

 #   camerawindow.cpp \
SOURCES += \
    attendance_terminal.cpp \
    login_window.cpp \
    logup_dialog.cpp \
    main.cpp \
    tcp_communication_window.cpp    \
    employee_info_manager.cpp


#    camerawindow.h \
HEADERS += \
    attendance_terminal.h \
    attendancingwindow.h \
    login_window.h \
    logup_dialog.h \
    tcp_communication_window.h  \
    employee_info_manager.h

 #头文件
INCLUDEPATH += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\SeetaFace\include   \
    E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\SeetaFace\include\seeta
INCLUDEPATH += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\opencv452\include   \
    E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\opencv452\include\opencv2
 #库文件(编译库)
LIBS += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\opencv452\x64\mingw\lib\libopencv*
LIBS += E:\yueqian_projects\Qt_projects\openCV\opencv-seetaface-qt-mingw\SeetaFace\lib\libSeeta*
#    camerawindow.ui \
FORMS += \
    attendance_terminal.ui \
    login_window.ui \
    logup_dialog.ui \
    tcp_communication_window.ui \
    employee_info_manager.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    background.qrc

DISTFILES +=
