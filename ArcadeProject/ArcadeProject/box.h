#pragma once
#include <math.h>
#include <algorithm>
#include "gameobject.h"

struct Box 
{
    float m_pos_x = 0.0f;
    float m_pos_y = 0.0f;
    float m_width = 1.0f;
    float m_height = 1.0f;


    /** Detects intersection (overlap) between this Box and another Box instance.
    *   \param other is a reference to another Box instance to check for collision with
    *   \return true if the two boxes overlap
    */
    bool intersect(Box& other)
    {
        return (fabs(m_pos_x - other.m_pos_x) * 2.0f < (m_width + other.m_width)) &&
            (fabs(m_pos_y - other.m_pos_y) * 2.0f < (m_height + other.m_height));
    }


    /** Dikia mas synarthsh poy antikatastei tis intersectDown kai intersectSideways
    *   epeidh to paixnidi mas einai top-down kai den mas einai xrhsimes
    *   pollaples synarthseis gia ta intersections
    */
    virtual std::pair<float, float> intersectAll(Box& other) {
        
        float dx = m_pos_x - other.m_pos_x; //diafora ston aksona x
        float dy = m_pos_y - other.m_pos_y; //diafora ston aksona y

        float overlap_x = (m_width + other.m_width) / 2.f - fabsf(dx);
        float overlap_y = (m_height + other.m_height) / 2.f - fabsf(dy);

        if (overlap_x <= 0.0f || overlap_y <= 0.0f)
            return { 0.0f, 0.0f };

        if (overlap_x < overlap_y) {
            float offset_x = (dx > 0.0f) ? overlap_x : -overlap_x; 
            return { offset_x, 0.0f };
        }
        else {
            float offset_y = (dy > 0.0f) ? overlap_y : -overlap_y; 
            return { 0.0f, offset_y };
        }
    }


    /** Default ctor
    */
    Box() {}

    /** Basic Box ctor.
    *   \param x is the x coordinate of the box center
    *   \param y is the y coordinate of the box center
    *   \param w is the width of the box
    *   \param h is the height of the box
    */
    Box(float x, float y, float w, float h)
        : m_pos_x(x), m_pos_y(y), m_width(w), m_height(h) {
    }
};
