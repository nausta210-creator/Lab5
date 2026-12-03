#pragma once
#include <string>

using namespace std;

const string GESTURE_NAMES[5] = {
    "Камень",   //0
    "Ножницы",  //1
    "Бумага",   //2
    "Ящерица",  //3
    "Спок"      //4
};

//матрица побед
const bool WIN_MATRIX[5][5] = {
    // К      Н      Б      Я      С
    {false, true,  false, true,  false}, //0:Камень бьет Ножницы(1) и Ящерицу(3)
    {false, false, true,  true,  false}, //1:Ножницы бьют Бумагу(2) и Ящерицу(3)
    {true,  false, false, false, true }, //2:Бумага бьет Камень(0) и Спока(4)
    {false, false, true,  false, true }, //3:Ящерица бьет Бумагу(2) и Спока(4)
    {true,  true,  false, false, false}  //4:Спок бьет Камень(0) и Ножницы(1)
};