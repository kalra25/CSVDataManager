TEMPLATE = app
TARGET = CSVDataManager

QT = core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
HEADERS += window.h
SOURCES +=  main.cpp window.cpp
CONFIG += console

