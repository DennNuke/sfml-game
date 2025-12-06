#include "SceneManager.h"

void SceneManager::addScene(const std::string& id, std::unique_ptr<Scene> scene) {
    // Add scene to map
    m_scenes[id] = std::move(scene);
}

void SceneManager::setScene(const std::string& id) {
    auto it = m_scenes.find(id);
    if (it != m_scenes.end()) {
        m_currentScene = it->second.get(); // point to the chosen scene
    } else {
        std::cerr << "SceneManager: Scene \"" << id << "\" not found!\n";
    }
}

void SceneManager::handleInput(const sf::Event &event) {
    if (m_currentScene)
        m_currentScene->handleInput(event);
}

void SceneManager::update(sf::RenderWindow& window) {
    if (m_currentScene){
        m_currentScene->update(window);
        m_currentScene->loadNextScene(*this);
    }
}

void SceneManager::draw(sf::RenderWindow &window) {
    if (m_currentScene)
        m_currentScene->draw(window);
}

SceneManager::~SceneManager() {
    // No manual delete needed — unique_ptr handles cleanup
    m_currentScene = nullptr;
}
