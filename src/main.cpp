#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

// Класс всплывающего окна для ввода текста
class DecorPromptPopup : public Popup<> {
protected:
    TextInput* m_input;

    bool setup() override {
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        this->setTitle("Auto Decor / Авто-Декор");

        // Создаем поле ввода текста (поддерживает UTF-8 для русского языка)
        m_input = TextInput::create(220.0f, "Enter decor / Введите декор (e.g. неон)");
        m_input->setPosition(winSize.width / 2, winSize.height / 2 + 10);
        this->m_mainLayer->addChild(m_input);

        // Кнопка применения
        auto btnMenu = CCMenu::create();
        btnMenu->setPosition(winSize.width / 2, winSize.height / 2 - 40);
        this->m_mainLayer->addChild(btnMenu);

        auto applyBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Generate"),
            this,
            menu_selector(DecorPromptPopup::onApply)
        );
        btnMenu->addChild(applyBtn);

        return true;
    }

    // Логика парсинга текста и генерации объектов
    void onApply(CCObject*) {
        std::string query = m_input->getString();
        // Переводим в нижний регистр для удобства проверок
        std::transform(query.begin(), query.end(), query.begin(), ::tolower);

        auto editorUI = EditorUI::get();
        if (!editorUI) return;

        // Получаем текущие выделенные объекты
        auto selected = editorUI->m_selectedObjects;
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("Ошибка", "Сначала выделите объекты!", "OK")->show();
            return;
        }

        // Словарь декора (ID объектов в GD)
        int decorObjectID = 0;
        
        // Проверяем ключевые слова на русском и английском
        if (query.find("glow") != std::string::npos || query.find("неон") != std::string::npos || query.find("свечение") != std::string::npos) {
            decorObjectID = 211; // ID стандартного свечения (glow)
        } 
        else if (query.find("spike") != std::string::npos || query.find("шипы") != std::string::npos) {
            decorObjectID = 8;   // ID базового шипа
        }
        else if (query.find("outline") != std::string::npos || query.find("контур") != std::string::npos) {
            decorObjectID = 61; // ID контурного блока
        }
        else {
            FLAlertLayer::create("Ошибка", "Декор не найден. Попробуйте: неон, шипы, контур", "OK")->show();
            return;
        }

        // Генерируем декор для каждого выделенного элемента
        CCArray* newObjects = CCArray::create();
        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();
            auto rotation = obj->getRotation();
            auto scale = obj->getScale();

            // Создаем новый объект декора
            auto decorObj = editorUI->createObject(decorObjectID, pos);
            if (decorObj) {
                decorObj->setRotation(rotation);
                decorObj->setScale(scale);
                // Если нужно — можно менять Z-Order или Color Channel
                // decorObj->setObjectColor(ColorActionSprite::create()); 
                
                newObjects->addObject(decorObj);
            }
        }

        // Снимаем выделение со старых объектов и выделяем новые сгенерированные
        if (newObjects->count() > 0) {
            editorUI->deselectAll();
            editorUI->selectObjects(newObjects, false);
        }

        this->onClose(nullptr);
    }

public:
    static DecorPromptPopup* create() {
        auto ret = new DecorPromptPopup();
        if (ret && ret->init(280.f, 160.f)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

// Хукаем интерфейс редактора для добавления кнопки
class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        // Ищем меню, куда можно добавить кнопку
        auto menu = this->getChildByID("build-tabs-menu");
        if (menu) {
            auto btnSprite = ButtonSprite::create("Decor", "bigFont.fnt", "GJ_button_01.png");
            btnSprite->setScale(0.6f);
            
            auto btn = CCMenuItemSpriteExtra::create(
                btnSprite,
                this,
                menu_selector(MyEditorUI::onAutoDecorButton)
            );
            
            btn->setID("auto-decor-button");
            menu->addChild(btn);
            menu->updateLayout();
        }
        return true;
    }

    void onAutoDecorButton(CCObject* sender) {
        DecorPromptPopup::create()->show();
    }
};
