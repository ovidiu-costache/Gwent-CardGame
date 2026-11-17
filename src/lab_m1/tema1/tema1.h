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
        // Tipuri de carti si datele unei carti
        enum class CardType
        {
            Damage, Heal, Shield, Scorch, FrostWeather, ClearWeather, Spy, WarHorn, Medic, Decoy, FogWeather, RainWeather
        };

        enum class Lane
        {
            Melee, Ranged, Siege, Any, None
        };

        struct Card
        {
            Card(CardType type, int value)
                : type(type), value(value), initialValue(value), allowedLane(GetAllowedLane(type))
            {
            }

            CardType type;
            int value;
            // Valoarea refacuta cand Medic recupereaza cartea
            int initialValue;
            Lane allowedLane;
            Lane lane = Lane::None;

            glm::vec2 position{0.0f};
            glm::vec2 targetPosition{0.0f};
            // Scorch poate bloca efectul doar pentru tura curenta
            bool effectCanceled = false;
            // O carte poate fi recuperata o singura data pe meci
            bool recoveredByMedic = false;
        };

        // Stari folosite in joc
        enum class Leader
        {
            Triangle, Square, Diamond, Cross, Hexagon, None
        };

        enum class OpponentTurn
        {
            Idle, Waiting, Moving, Flipping
        };

        enum class GameResult
        {
            InProgress, PlayerWon, OpponentWon, Draw
        };

        // Desenarea tablei, a cartilor si a liderilor
        void Update(float deltaTimeSeconds) override;

        void DrawShape(Mesh* mesh, float x, float y, float width, float height, const glm::vec3& color, float angle = 0.0f);
        void DrawRect(float x, float y, float width, float height, const glm::vec3& color);
        void DrawPanel(float x, float y, float width, float height, const glm::vec3& border, const glm::vec3& fill);

        void DrawLeaderMenu();
        void DrawLeader(Leader leader, float x, float y, float size, const glm::vec3& color);
        void DrawBoard();
        void DrawGameResult(GameResult result);
        void DrawSide(float handY, bool playerSide, float sideY, int health, int shield, const glm::vec3& accent);

        void DrawCardRow(const std::vector<Card>& cards, bool faceUp, float scale, int skippedIndex = -1);
        void DrawCard(const Card& card, bool faceUp, float scale);
        void DrawOpponentHand();
        void DrawOpponentCard();
        void DrawDeck(float x, float y);
        void DrawCardBack(float x, float y);
        void DrawCardFace(const Card& card, float x, float y);
        void DrawCardSymbol(CardType type, float x, float y);

        // Comenzi si tragerea cartilor
        void OnKeyPress(int key, int mods) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;

        // Impartire, aranjare si deplasare
        void UpdateDealing(float deltaTimeSeconds);
        void DealCard(std::vector<Card>& hand, Card card, float deckY, float handY);

        static float GetLaneY(Lane lane, bool playerSide);
        static Lane GetAllowedLane(CardType type);
        bool CanPlaceInLane(const Card& card, Lane lane, const std::vector<Card>& field) const;
        void ArrangeCards(std::vector<Card>& cards, float y);
        void ArrangeField(std::vector<Card>& field, bool playerSide);
        void UpdateCardPositions(std::vector<Card>& cards, float blend, int skippedIndex = -1);
        // Tura poate continua dupa ce cartile au ajuns la destinatie
        bool CardsAtTargets(const std::vector<Card>& cards) const;

        // Mutari si efectele cartilor
        bool CanPlayCard(const std::vector<Card>& hand, const std::vector<Card>& field) const;
        void PlaceCard(std::vector<Card>& hand, std::vector<Card>& field, int handIndex, int fieldIndex, Lane lane, bool& warHornPending);
        void PlayOpponentCard();
        void UpdateOpponentTurn(float deltaTimeSeconds);

        void ResolveTurnEffects();

        static int GetEffectValue(const Card& card, Lane boostedLane);
        bool ApplyScorch(std::vector<Card>& cards, int targetValue, Lane boostedLane);
        bool ApplySpy(std::vector<Card>& cards, std::vector<Card>& hand, std::vector<Card>& targetHand, int targetCount);
        void ApplyMedic(Card* card, std::vector<Card>& usedCards, std::vector<Card>& hand, float deckY, float handY);
        int UseTemporaryCards(std::vector<Card>& cards, CardType type);
        static bool IsLaneWeather(CardType type);
        void UseLaneWeatherCards(std::vector<Card>& cards, int weatherCounts[]);
        void ApplyWarHorn(Card& card, bool& warHornPending);
        void RemoveExhaustedCards(std::vector<Card>& cards, std::vector<Card>& usedCards, bool playerSide);
        int SumCardValues(const std::vector<Card>& cards, CardType type, Lane boostedLane) const;

        // Alegerea liderului si abilitatile lui
        void SelectLeader(const glm::vec2& mouse);
        void ActivatePlayerLeader();
        bool RevealOpponentCards();
        bool DestroyStrongestEnemyMelee();

        // Runde si meci
        void ResetMatch();
        void ResetRound();
        void UpdateMatchTitle();

        void CheckRoundOver();
        void DiscardField(std::vector<Card>& field, std::vector<Card>& usedCards);

        // Forme si shader refolosite la desenare
        Mesh* square;
        Mesh* triangle;
        Shader* colorShader;
        GLint colorLocation;

        // Lideri si starea abilitatilor
        Leader playerLeader = Leader::None;
        Leader opponentLeader = Leader::None;
        bool playerLeaderUsed = false;
        // Abilitatea se aplica la rezolvarea turei
        Leader pendingLeaderEffect = Leader::None;
        std::vector<int> revealedOpponentCards;
        float revealTime = 0.0f;

        // Cartile din mana, de pe tabla si din teancul folosit
        std::vector<Card> playerHand;
        std::vector<Card> opponentHand;
        std::vector<Card> playerField;
        std::vector<Card> opponentField;
        std::vector<Card> playerUsedCards;
        std::vector<Card> opponentUsedCards;

        // Viata si scutul din runda curenta
        int playerHealth;
        int opponentHealth;
        int playerShield;
        int opponentShield;

        // Dublarea ramane in asteptare pana la urmatoarea plasare
        bool playerWarHornPending = false;
        bool opponentWarHornPending = false;

        // Numarul de carti impartite pe jucator de la inceputul meciului
        int cardsDealt;
        float dealTime;
        // Comenzile se deblocheaza dupa ce se asaza cartile impartite
        bool dealingComplete;

        // Runda curenta si rezultatul meciului
        int roundNumber;
        int playerCrystals;
        int opponentCrystals;
        GameResult roundResult = GameResult::InProgress;
        GameResult matchResult = GameResult::InProgress;
        // Cartile jucate in tura curenta pot fi si in mijlocul randului
        int playerPlayedIndex = -1;
        int opponentPlayedIndex = -1;

        // Starea si timpii mutarii adverse
        OpponentTurn opponentTurn = OpponentTurn::Idle;
        float opponentWaitTime = 0.0f;
        float flipTime = 0.0f;

        // Aplica aceeasi transformare tuturor formelor unei carti
        glm::mat4 cardTransform{1.0f};

        // Cartea prinsa cu mouse-ul si distanta fata de cursor
        int selectedCardIndex = -1;
        glm::vec2 dragOffset{0.0f};
    };
}
