QT -= gui

CONFIG += c++17 console
CONFIG -= app_bundle

# implement your dependpath to opencv library
LIBS += -LC:\opencv1\opencv\build\install\x64\vc15\lib -lopencv_dnn_superres454d -lopencv_core454d -lopencv_imgproc454d -lopencv_highgui454d -lopencv_imgcodecs454d -lopencv_videoio454d -lopencv_video454d -lopencv_calib3d454d -lopencv_photo454d -lopencv_features2d454d -lopencv_dnn454d
INCLUDEPATH += C:\opencv1\opencv\build\install\include
DEPENDPATH += C:\opencv1\opencv\build\install\include

SOURCES += \
        gaussianblur.cpp \
        main.cpp

HEADERS += \
    gaussianblur.h
