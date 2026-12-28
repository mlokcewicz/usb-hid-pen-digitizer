//------------------------------------------------------------------------------

/// @file exti.h
/// @note Copyright (C) Michał Łokcewicz. All rights reserved.

//------------------------------------------------------------------------------

#ifndef EXTI_H_
#define EXTI_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------

#include <stdbool.h>
#include <stdint.h>

//------------------------------------------------------------------------------

enum exti_line
{
    EXTI_LINE0 = 0,
    EXTI_LINE1,
    EXTI_LINE2,
    EXTI_LINE3,
    EXTI_LINE4,
    EXTI_LINE5,
    EXTI_LINE6,
    EXTI_LINE7,
    EXTI_LINE8,
    EXTI_LINE9,
    EXTI_LINE10,
    EXTI_LINE11,
    EXTI_LINE12,
    EXTI_LINE13,
    EXTI_LINE14,
    EXTI_LINE15,
};

enum exti_port
{
    EXTI_PORT_A = 0,
    EXTI_PORT_B,
    EXTI_PORT_C,
    EXTI_PORT_D,
    EXTI_PORT_E,
    EXTI_PORT_F,
    EXTI_PORT_G,
    EXTI_PORT_H,
    EXTI_PORT_I,
};

//------------------------------------------------------------------------------

typedef void (*exti_line_cb)(void);

//------------------------------------------------------------------------------

struct exti_cfg 
{
    enum exti_line line;
    enum exti_port port;
    bool enable;
    bool rising_edge;
    bool falling_edge;
    uint8_t irq_priority;

    exti_line_cb line_cb;
};

//------------------------------------------------------------------------------

/// @brief Configurest external interrupt for given line and port
/// @param cfg external interrupt configuration
/// @return true if configured correctly, otherwise false
bool exti_config(struct exti_cfg *cfg);

//------------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif /* EXTI_H_ */

//------------------------------------------------------------------------------
