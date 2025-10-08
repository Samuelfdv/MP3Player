#ifndef EQUALIZER_H
#define EQUALIZER_H

class Equalizer {
public:
    Equalizer();
    
    // Controles das bandas (baixo, médio, alto)
    void setLowGain(float gain);
    void setMidGain(float gain);
    void setHighGain(float gain);
    
    // Presets
    void setFlat();
    void setRock();
    void setJazz();
    void setClassical();
    
    // Getters
    float getLowGain() const;
    float getMidGain() const;
    float getHighGain() const;

private:
    float lowGain_;
    float midGain_;
    float highGain_;
};

#endif