#pragma once

#include "bmp.h"


enum class WatermarkPosition {
    BottomRight,   
    Center,       
    TopLeft        
};


// Накладывает водяной знак mark на изображение base с коэффициентом alpha
// прозрачности alpha (0.0 — только base, 1.0 — только mark).
// Возвращает новое изображение — копию base с изменённой областью.
BmpImage applyWatermark(BmpImage base, const BmpImage& mark, double alpha = 0.5, WatermarkPosition position = WatermarkPosition::BottomRight);
