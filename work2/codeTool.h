#pragma once
#include<random>
#include<chrono>
#include<iostream>
// 定义各个类型在一串电压值里有多少位
#define START_DIGIT 1
#define END_DIGIT 1
#define DATA_DIGIT 7

#define ALLDIGITCOUNT (START_DIGIT + END_DIGIT + DATA_DIGIT) // 单次传输总的位数

const double Volt[2] = { 15.0, -15.0 };

int rs232c_encode(double* volts, int volts_size, const char* msg, int size); 
int rs232c_decode(char* msg, int size, const double* volts, int volts_size);