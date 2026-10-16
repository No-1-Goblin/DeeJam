#pragma once

#include <gl2d.h>

inline GL_TEXTURE_SIZE_ENUM sizeToEnum(int size) {
    int index = 0;
    // Subtract 3 to map 8 to 0, 16 to 1, 32 to 2, etc.
    while (size > 1) {
        size >>= 1; // Right shift by 1 (equivalent to dividing by 2)
        index++;   // Increase the index
    }
    
    // Adjust the index to start from 0 for 8
    return (GL_TEXTURE_SIZE_ENUM)(index - 3);
}
