#pragma once

/**
 * @brief Driver for the voltage rails
 *
 */
class Rails {
public:
  /**
   * @brief Turn on/off the 3V3 rail
   *
   * @param enabled true for enable, false for disable
   */
  static void set_3_3V(bool enabled);

  /**
   * @brief Turn on/off the 5V rail
   *
   * @param enabled true for enable, false for disable
   */
  static void set_5V(bool enabled);

  /**
   * @brief Turn on/off the 12V rail
   *
   * @param enabled true for enable, false for disable
   */
  static void set_12V(bool enabled);

  /**
   * @brief Turn on/off the VBATT rail
   *
   * @param enabled true for enable, false for disable
   */
  static void set_VBATT(bool enabled);

  /**
   * @brief Perform the standard startup sequence
   *
   */
  static void startup_sequence();

  /**
   * @brief Perform a soft (controlled) shutdown
   *
   */
  static void shutdown_soft();

  /**
   * @brief Perform a hard (emergency) shutdown
   *
   */
  static void shutdown_hard();

private:
  /* Whether the VBATT rail is on. If not on, doesn't allow the other rails to
   * turn on*/
  static bool _VBATT_enabled;

  /* Whether the 12V rail is on. Used as the 12V rail has a startup sequence*/
  static bool _12V_enabled;
};