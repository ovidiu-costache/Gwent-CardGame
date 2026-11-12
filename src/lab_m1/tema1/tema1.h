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
            Damage, Heal, Shield, Scorch, FrostWeather, ClearWeather, Spy, WarHorn
        };

        enum class OpponentTurn
        {
            Idle, Waiting, Moving, Flipping
        };

        enum class GameResult
        {
            InProgress, PlayerWon, OpponentWon, Draw
        };

        struct Card
        {
            Card() = default;

            Card(CardType type, int value)
                : type(type), value(value)
            {
            }

            CardType type;
            int value;

            glm::vec2 position{0.0f};
            glm::vec2 targetPosition{0.0f};
            bool effectCanceled = false;
        };

        void Update(float deltaTimeSeconds) override;

        void OnKeyPress(int key, int mods) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;

        void StartDealing();
        void UpdateDealing(float deltaTimeSeconds);
        void DealCard(std::vector<Card>& hand, Card card, float deckY, float handY);

        void ArrangeCards(std::vector<Card>& cards, float y);
        void UpdateCardPositions(std::vector<Card>& cards, float blend, int skippedIndex = -1);
        bool CardsAtTargets(const std::vector<Card>& cards) const;

        void PlayOpponentCard();
        void UpdateOpponentTurn(float deltaTimeSeconds);

        void ResolveTurnEffects(bool opponentPlayedCard);
        void CheckGameOver();
        bool ApplyScorch(std::vector<Card>& cards, int targetValue);
        bool ApplySpy(std::vector<Card>& cards, std::vector<Card>& hand, std::vector<Card>& targetHand, int targetCount);
        int UseTemporaryCards(std::vector<Card>& cards, CardType type);
        void ApplyWarHorn(Card& card, bool& warHornPending);
        void RemoveExhaustedCards(std::vector<Card>& cards, float y);
        int SumCardValues(const std::vector<Card>& cards, CardType type) const;

        void DrawShape(Mesh* mesh, float x, float y, float width, float height,
                       const glm::vec3& color, float angle = 0.0f);
        void DrawRect(float x, float y, float width, float height, const glm::vec3& color);
        void DrawPanel(float x, float y, float width, float height,
                       const glm::vec3& border, const glm::vec3& fill);

        void DrawBoard();
        void DrawGameResult();
        void DrawSide(float handY, float fieldY, float sideY, int health, int shield, const glm::vec3& accent);

        void DrawCardRow(const std::vector<Card>& cards, bool faceUp, int skippedIndex = -1);
        void DrawOpponentCard();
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
        std::vector<Card> playerField;
        std::vector<Card> opponentField;

        int playerHealth;
        int opponentHealth;
        int playerShield;
        int opponentShield;

        bool playerWarHornPending = false;
        bool opponentWarHornPending = false;

        int cardsDealt;
        float dealTime;
        bool dealingComplete;

        GameResult gameResult = GameResult::InProgress;
        bool playerPlayedCard = false;

        OpponentTurn opponentTurn = OpponentTurn::Idle;
        float opponentWaitTime = 0.0f;
        float flipTime = 0.0f;

        glm::mat4 cardFlipTransform{1.0f};

        int selectedCardIndex = -1;
        glm::vec2 dragOffset{0.0f};
    };
}
