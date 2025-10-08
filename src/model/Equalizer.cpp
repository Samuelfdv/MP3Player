#include "Equalizer.h"

Equalizer::Equalizer() : lowGain_(0.0f), midGain_(0.0f), highGain_(0.0f) {}

void Equalizer::setLowGain(float gain) { lowGain_ = std::max(-12.0f, std::min(12.0f, gain)); }
void Equalizer::setMidGain(float gain) { midGain_ = std::max(-12.0f, std::min(12.0f, gain)); }
void Equalizer::setHighGain(float gain) { highGain_ = std::max(-12.0f, std::min(12.0f, gain)); }

void Equalizer::setFlat() {
    lowGain_ = 0.0f;
    midGain_ = 0.0f;
    highGain_ = 0.0f;
}

void Equalizer::setRock() {
    lowGain_ = 6.0f;
    midGain_ = 3.0f;
    highGain_ = 8.0f;
}

void Equalizer::setJazz() {
    lowGain_ = 4.0f;
    midGain_ = 2.0f;
    highGain_ = 5.0f;
}

void Equalizer::setClassical() {
    lowGain_ = 3.0f;
    midGain_ = 1.0f;
    highGain_ = 6.0f;
}

float Equalizer::getLowGain() const { return lowGain_; }
float Equalizer::getMidGain() const { return midGain_; }
float Equalizer::getHighGain() const { return highGain_; }