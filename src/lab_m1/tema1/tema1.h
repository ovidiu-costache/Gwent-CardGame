#pragma once

#include <vector>

#include "components/simple_scene.h"

namespace m1
{
    class Tema1 : public gfxc::SimpleScene
    {
     public:
        void Init() override;

     private:
        enum class CardType
        {
            Damage, Heal, Shield, Scorch, FrostWeather, ClearWeather
        };

        struct Card
        {
            CardType type;
            int value;
        };

        void Update(float deltaTimeSeconds) override;
        void DrawShape(Mesh* mesh, float x, float y, float width, float height,
                       const glm::vec3& color, float angle = 0.0f);
        void DrawRect(float x, float y, float width, float height, const glm::vec3& color);
        void DrawPanel(float x, float y, float width, float height,
                       const glm::vec3& border, const glm::vec3& fill);
        void DrawBoard();
        void DrawSide(float handY, float fieldY, float sideY, int health, const glm::vec3& accent);
        void DrawHand(const std::vector<Card>& hand, float y, bool faceUp);
        void DrawDeck(float x, float y);
        void DrawCardBack(float x, float y);
        void DrawCardFace(const Card& card, float x, float y);
        void DrawCardSymbol(CardType type, float x, float y);

        Mesh* square;
        Mesh* triangle;
        Shader* colorShader;
        GLint colorLocation;
        std::vector<Card> playerHand;
        std::vector<Card> opponentHand;
    };
}
