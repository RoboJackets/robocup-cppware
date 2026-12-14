#pragma once

/* Battery Status Reader */

// Battery balance leads scaling constants
#define BATT_CELL0_DEFAULT_SCALE 1.55f
#define BATT_CELL1_DEFAULT_SCALE 3.05f
#define BATT_CELL2_DEFAULT_SCALE 4.63f
#define BATT_CELL3_DEFAULT_SCALE 6.46f
#define BATT_CELL4_DEFAULT_SCALE 7.66f

// Number of battery cells
#define BATT_NUM_CELLS 5

// State of Charge table for high-performance LiPo (per cell)
// Assumes each cell tops out at 4.25V
// Voltages in Volts, percent as a fraction (0.0 - 1.0)

// FIXME: This table is a placeholder until actual values are measured.
#define SOC_POINTS 32
const float BATT_SOC_VOLTS[SOC_POINTS] = {
    3.30f,  3.45f,  3.50f,  3.55f,  3.59f,  3.62f,  3.67f,  3.69f,
    3.71f,  3.725f, 3.74f,  3.755f, 3.77f,  3.785f, 3.80f,  3.815f,
    3.83f,  3.86f,  3.88f,  3.90f,  3.925f, 3.95f,  3.975f, 4.00f,
    4.025f, 4.05f,  4.075f, 4.10f,  4.125f, 4.15f,  4.20f,  4.25f};
const float BATT_SOC_PERCENT[SOC_POINTS] = {
    0.00f, 0.02f,  0.03f,  0.04f,  0.055f, 0.07f,  0.12f, 0.155f,
    0.19f, 0.225f, 0.26f,  0.295f, 0.33f,  0.365f, 0.40f, 0.435f,
    0.47f, 0.54f,  0.575f, 0.61f,  0.645f, 0.68f,  0.71f, 0.74f,
    0.77f, 0.80f,  0.825f, 0.85f,  0.875f, 0.90f,  0.95f, 1.00f};
