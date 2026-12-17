#pragma once
// Состояние ввода за кадр. Заполняется из SDL (геймпад, клавиатура) в backend.
struct Input {
    float moveX = 0, moveY = 0;      // левый стик, -1..1
    bool up = false, down = false, confirm = false, back = false;
    bool jump = false, dash = false, shoot = false, parry = false;
};
