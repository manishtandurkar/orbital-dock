#pragma once

class SceneNode;
struct RenderSettings;

class SceneGraphPanel {
public:
    void draw(const SceneNode& root) const;
    void drawGraphicsControls(RenderSettings& settings, int& stereoModeIndex) const;

private:
    void drawNode(const SceneNode& node) const;
};
