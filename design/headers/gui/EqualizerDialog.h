#ifndef EQUALIZERDIALOG_H
#define EQUALIZERDIALOG_H

#include <QDialog>
#include <memory>

class Equalizer;
class QSlider;
class QComboBox;

class EqualizerDialog : public QDialog {
    Q_OBJECT

public:
    explicit EqualizerDialog(std::shared_ptr<Equalizer> equalizer, 
                           QWidget* parent = nullptr);

private slots:
    void onLowGainChanged(int value);
    void onMidGainChanged(int value);
    void onHighGainChanged(int value);
    void onPresetChanged(int index);
    void onApplyClicked();
    void onResetClicked();

private:
    void setupUI();
    void updateDisplay();
    
    std::shared_ptr<Equalizer> equalizer_;
    QSlider* lowGainSlider_;
    QSlider* midGainSlider_;
    QSlider* highGainSlider_;
    QComboBox* presetComboBox_;
};

#endif