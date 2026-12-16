#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/SliderNode.hpp>
#include <Geode/ui/Toggler.hpp>
#include "config.hpp"

using namespace geode::prelude;

class SetupColorConfigUI : public Popup, public cocos2d::extension::ColorPickerDelegate
{
    bool allowEffects = false;
    ColorConfig defaultConfig;
    ColorConfig startConfig;
    ColorConfig currentConfig;
    std::function<void(ColorConfig)> onFinishFunc = nullptr;
    CCLayerColor* startColor = nullptr;
    CCLayerColor* endColor = nullptr;
    CCNode* pickerWrapper = nullptr;
    cocos2d::extension::CCControlColourPicker* picker = nullptr;
    CCNode* typeMenu = nullptr;
    CCNode* bottomLeft = nullptr;
    std::map<Toggler*, ColorConfigType> configTypes = {};
    CCNode* gradientPreviewContainer = nullptr;
    std::unordered_map<CCLayerColor*, float> gradientPreviewSprites = {};
    CCNode* gradientTimePreview = nullptr;
    std::vector<CCNode*> gradientLines = {};
    int selectedGradientLine = 0;
    CCNode* gradientLineConfigNode = nullptr;
    CCSprite* gradientLineColor = nullptr;
    SliderNode* gradientLineLocation = nullptr;
    TextInput* gradientLinePositionInput = nullptr;
    CCMenuItemSpriteExtra* gradientAddStepBtn = nullptr;
    CCMenuItemSpriteExtra* gradientDelStepBtn = nullptr;
    CCMenu* gradientStepRow = nullptr;
    CCMenu* topRightMenu = nullptr;
    SliderNode* speedSlider = nullptr;
    TextInput* speedInput = nullptr;
    CCNode* colArea = nullptr;
    TextInput* rInput = nullptr;
    TextInput* gInput = nullptr;
    TextInput* bInput = nullptr;
    TextInput* hexInput = nullptr;
    Toggler* gradientMappedToggle = nullptr;
    Toggler* gradientProgressToggle = nullptr;
    Toggler* gradientScrollToggle = nullptr;
    CCLabelBMFont* gradientProgressLabel = nullptr;
    CCLabelBMFont* gradientScrollLabel = nullptr;
    Button* spreadInfoBtn = nullptr;
    Button* progressInfoBtn = nullptr;
    Button* scrollInfoBtn = nullptr;
    Toggler* gradientMirrorToggle = nullptr;
    CCLabelBMFont* gradientMirrorLabel = nullptr;
    ProgressBar* gradientPreviewBar = nullptr;
    std::vector<CCSprite*> barOverlaySegments;
    CCNode* gradientOptsMenu = nullptr;
    bool m_subPopupOpen = false;
    bool m_epilepsyWarned = false;
    float m_previewTime = 0.f;

    void openColorPicker(ccColor3B initial, CCSprite* target, std::function<void(ccColor3B)> onPick);

public:
    static SetupColorConfigUI* create(const std::function<void(ColorConfig)>& onFinishFunc, bool allowEffects = true);
    bool init(const std::function<void(ColorConfig)>& pOnFinishFunc, bool pAllowEffects);

    void onClose(CCObject* sender) override;
    void onChangeType(Toggler* sender);
    void onToggleGradientMapped(bool toggled);
    void onToggleGradientProgress(bool toggled);
    void onToggleGradientScroll(bool toggled);
    void onToggleGradientMirror(bool toggled);
    void onSetDefault(CCObject* sender);
    void onUndoChanged(CCObject* sender);
    void onSelectGradientLine(CCObject* sender);
    void onChangeGradientLineColor();
    void onAddGradientStep(CCObject* sender);
    void onDeleteGradientStep(CCObject* sender);
    void onSpreadInfo();
    void onProgressInfo();
    void onScrollInfo();
    void onPresets(CCObject*);
    void onDistributeStops(CCObject*);
    void onCloseLoop(CCObject*);

    void setStartConfig(const ColorConfig& config);
    void setDefaultConfig(const ColorConfig& config);
    void updateUI();
    void updateGradientBarMode();
    void updateInputs(const CCNode* except) const;
    void applyChromaSpeed(float speed);
    void warnHighChromaSpeed();
    void updateGradientPositionInput() const;
    void colorValueChanged(cocos2d::ccColor3B color) override;

    void addTypeButtons(CCNode* menu);
    void updateTypeButtons(const Toggler* excluding) const;

    void createGradientPreview();
    void updateGradientPreview();
    CCNode* createGradientLine(bool timePreview, ccColor3B col = ccWHITE, bool selected = false, int tag = 0);
    void updateGradientLines();

    void update(float dt) override;
};

struct Preset
{
    std::string name;
    ColorConfig config;
};

class PresetPopup : public Popup, public FLAlertLayerProtocol
{
    struct CellRef
    {
        ProgressBar* bar;
        std::vector<CCSprite*> segments;
        ColorConfig config;
        std::vector<ColorConfig::GradientLocation> sortedStops;
    };

    std::function<void(ColorConfig)> m_onSelect;
    ColorConfig m_currentConfig;
    ScrollLayer* m_scroll = nullptr;
    std::vector<Preset> m_presets;
    std::vector<CellRef> m_cellRefs;
    float m_previewTime = 0.f;
    std::string m_pendingPresetName;

    void rebuildList();
    CCNode* createCell(const Preset& preset, int index, float width);
    void loadPresets();
    void savePresets();

public:
    static PresetPopup* create(const ColorConfig& current, std::function<void(ColorConfig)> onSelect);
    bool init(const ColorConfig& current, std::function<void(ColorConfig)> onSelect);
    void update(float dt) override;
    void onSavePreset(CCObject*);
    void onDeletePreset(CCObject* sender);
    void onSelectPreset(CCObject* sender);
    void FLAlert_Clicked(FLAlertLayer* alert, bool btn2) override;
};
