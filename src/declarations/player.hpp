#pragma once

#include "./racket.hpp"

class Player : public Racket {

    public:
        int score = 0;
        int level = 1;
        int lives = 5;

};