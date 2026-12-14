#pragma once
template <typename T>                 
T lerp(T a, T b, float t) {
    return a + (b - a) * t;            
}