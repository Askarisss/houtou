#include "Utils.h"

sf::Vector2f normalized(sf::Vector2f vector) {
    float magnitude = sqrt((vector.x * vector.x) + (vector.y * vector.y));
    if (magnitude != 0) {
        return { vector.x / magnitude, vector.y / magnitude };
    }
    return vector;

}