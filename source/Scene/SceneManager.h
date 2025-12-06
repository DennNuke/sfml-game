#include <map>
#include <unordered_map>
#include <memory> // For std::unique_ptr
#include "Scene.h"

class SceneManager {
public:
    void addScene(const std::string& id, std::unique_ptr<Scene> scene);
    void setScene(const std::string& id);
    void handleInput(const sf::Event& event);
    void update(sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);

    ~SceneManager();

private:
    std::unordered_map<std::string, std::unique_ptr<Scene>> m_scenes;
    Scene* m_currentScene = nullptr; // non-owning pointer to current scene
};