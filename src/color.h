#pragma once

#include <algorithm>
#include <cstdint>

//! A 24 bit color
struct Color {
  uint8_t r_;
  uint8_t g_;
  uint8_t b_;
  // Alpha (unused right now)
  uint8_t a_;

  Color() {
    this->r_ = 0;
    this->g_ = 0;
    this->b_ = 0;
    this->a_ = 0;
  }

  Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    this->r_ = r;
    this->g_ = g;
    this->b_ = b;
    this->a_ = a;
  }

  Color& operator*=(double scalar) {
    r_ = static_cast<uint8_t>(std::clamp(r_ * scalar, 0.0, 255.0));
    g_ = static_cast<uint8_t>(std::clamp(g_ * scalar, 0.0, 255.0));
    b_ = static_cast<uint8_t>(std::clamp(b_ * scalar, 0.0, 255.0));
    return *this;
  }

  friend Color operator*(Color lhs, double scalar) {
    lhs *= scalar;
    return lhs;
  }

  friend Color operator*(double scalar, Color rhs) {
    rhs *= scalar;
    return rhs;
  }

  Color& operator+=(const Color& rhs) {
    this->r_ = static_cast<uint8_t>(std::clamp(r_ + rhs.r_, 0, 255));
    this->g_ = static_cast<uint8_t>(std::clamp(g_ + rhs.g_, 0, 255));
    this->b_ = static_cast<uint8_t>(std::clamp(b_ + rhs.b_, 0, 255));
    return *this;
  }

  Color operator+(const Color& rhs) const {
    Color temp = *this;
    temp += rhs;
    return temp;
  }

  static Color Blue() { return Color(0, 0, 255, 255); }
  static Color Red() { return Color(255, 0, 0, 255); }
  static Color Green() { return Color(0, 255, 0, 255); }
  static Color Yellow() { return Color(255, 255, 0, 255); }
  static Color Magenta() { return Color(255, 0, 255, 255); }
  static Color Cyan() { return Color(0, 255, 255, 255); }
};
