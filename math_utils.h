#ifndef UTILS_H
#define UTILS_H

class vec2{
private:
    float x;
    float y;
public:
    vec2(float x,float y): x(x),y(y){}

    float getx()const {
        return x;
    }
    float gety()const {
        return y;
    }

};

#endif //UTILS_H
