#include "../../include/Global/ServiceLocator.h"
#include "../../include/Main/GameService.h" // ? Include for GameState access

namespace Global
{
    static ServiceLocator* instance = nullptr;

    ServiceLocator::ServiceLocator()
        : event_service(nullptr),
        graphic_service(nullptr),
        sound_service(nullptr),
        ui_service(nullptr),
        time_service(nullptr),
        level_service(nullptr)
    {
        createServices();
    }

    ServiceLocator::~ServiceLocator()
    {
        clearAllServices();
    }

    ServiceLocator* ServiceLocator::getInstance()
    {
        if (instance == nullptr)
        {
            instance = new ServiceLocator();
        }
        return instance;
    }

    void ServiceLocator::createServices()
    {
        event_service = new Event::EventService();
        graphic_service = new Graphics::GraphicService();
        sound_service = new Sound::SoundService();
        ui_service = new UI::UIService();
        time_service = new Time::TimeService();
        level_service = new Level::LevelService();
    }

    void ServiceLocator::clearAllServices()
    {
        delete event_service;
        delete graphic_service;
        delete sound_service;
        delete ui_service;
        delete time_service;
        delete level_service;

        event_service = nullptr;
        graphic_service = nullptr;
        sound_service = nullptr;
        ui_service = nullptr;
        time_service = nullptr;
        level_service = nullptr;
    }

    void ServiceLocator::initialize()
    {
        event_service->initialize();
        graphic_service->initialize();
        sound_service->initialize();
        ui_service->initialize();
        time_service->initialize();
        level_service->initialize();
    }

    void ServiceLocator::update()
    {
        event_service->update();
        time_service->update();

        // ? Use Main::GameService::getGameState()
        if (Main::GameService::getGameState() == Main::GameState::GAMEPLAY)
        {
            level_service->update();
        }
    }

    void ServiceLocator::render()
    {
        graphic_service->render();

        // ? Use Main::GameService::getGameState()
        if (Main::GameService::getGameState() == Main::GameState::GAMEPLAY)
        {
            level_service->render();
        }
    }

    Event::EventService* ServiceLocator::getEventService()
    {
        return event_service;
    }

    Graphics::GraphicService* ServiceLocator::getGraphicService()
    {
        return graphic_service;
    }

    Sound::SoundService* ServiceLocator::getSoundService()
    {
        return sound_service;
    }

    UI::UIService* ServiceLocator::getUIService()
    {
        return ui_service;
    }

    Time::TimeService* ServiceLocator::getTimeService()
    {
        return time_service;
    }

    Level::LevelService* ServiceLocator::getLevelService()
    {
        return level_service;
    }

    void ServiceLocator::deleteServiceLocator()
    {
        clearAllServices();
        delete instance;
        instance = nullptr;
    }
}
