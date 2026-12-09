#include "lab_m1/tema1/tema1.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <utility>

namespace
{
    const float logicWidth = 16.0f;
    const float logicHeight = 9.0f;
    const float centerX = logicWidth / 2.0f;

    const float rowWidth = 11.72f;
    const float fieldCardAreaWidth = 10.56f;
    const float laneHeight = 0.82f;
    const float laneStep = 0.89f;
    const int laneCount = 3;

    const float playerHandY = 0.95f;
    const float opponentHandY = logicHeight - playerHandY;
    const float playerFieldY = 3.84f;
    const float opponentFieldY = logicHeight - playerFieldY;
    const float playerSideY = 2.37f;
    const float opponentSideY = logicHeight - playerSideY;
    const float deckX = 14.77f;

    const float cardWidth = 1.04f;
    const float cardHeight = 1.48f;
    const float handCardScale = 0.80f;
    const float boardCardScale = 0.50f;

    const float leaderTileSize = 1.70f;
    const float leaderPanelWidth = 1.34f;
    const float leaderPanelHeight = 1.10f;

    const int initialHandSize = 10;
    const int maxRounds = 3;
    const int initialCrystals = 2;
    const int maxHealth = 10;
    const int maxRevealedCards = 3;

    const float dealInterval = 0.30f;
    const float opponentDelay = 1.0f;
    const float flipDuration = 0.60f;
    const float revealDuration = 4.0f;

    const glm::vec3 ink(0.05f, 0.10f, 0.15f);
    const glm::vec3 ivory(0.95f, 0.95f, 0.85f);
    const glm::vec3 gold(0.65f, 0.55f, 0.30f);
    const glm::vec3 playerAccent(0.35f, 0.75f, 0.65f);
    const glm::vec3 opponentAccent(0.80f, 0.45f, 0.35f);
    const glm::vec3 leaderColors[] = {
        opponentAccent, playerAccent, gold,
        glm::vec3(0.45f, 0.65f, 0.90f), glm::vec3(0.75f, 0.50f, 0.80f)
    };

    glm::vec2 GetLeaderMenuPosition(int index)
    {
        return glm::vec2(centerX + (index - 2) * 2.25f, logicHeight / 2.0f);
    }

    // Valorile pe coloane
    glm::mat3 Translate(float x, float y)
    {
        return glm::mat3(1, 0, 0,
                         0, 1, 0,
                         x, y, 1);
    }

    glm::mat3 Rotate(float angle)
    {
        float c = std::cos(angle);
        float s = std::sin(angle);

        return glm::mat3(c, s, 0,
                         -s, c, 0,
                         0, 0, 1);
    }

    glm::mat4 RotateOY(float angle)
    {
        float c = std::cos(angle);
        float s = std::sin(angle);

        return glm::mat4(c, 0, -s, 0,
                         0, 1, 0, 0,
                         s, 0, c, 0,
                         0, 0, 0, 1);
    }

    glm::mat3 Scale(float x, float y)
    {
        return glm::mat3(x, 0, 0,
                         0, y, 0,
                         0, 0, 1);
    }

    // Pastrez translatia 2D in ultima coloana ca sa pot folosi si rotatia pe OY
    glm::mat4 ToMat4(const glm::mat3& matrix)
    {
        return glm::mat4(
            glm::vec4(matrix[0].x, matrix[0].y, 0, 0),
            glm::vec4(matrix[1].x, matrix[1].y, 0, 0),
            glm::vec4(0, 0, 1, 0),
            glm::vec4(matrix[2].x, matrix[2].y, 0, 1));
    }

    // Folosesc aceeasi scara pe ambele axe si impart spatiul ramas la margini
    float GetViewportScale(int width, int height, glm::vec2& offset)
    {
        float scale = std::min(width / logicWidth, height / logicHeight);
        offset = glm::vec2(width - logicWidth * scale, height - logicHeight * scale) / 2.0f;

        return scale;
    }

    bool MouseToLogic(int mouseX, int mouseY, glm::vec2& mouse)
    {
        GLFWwindow* handle = glfwGetCurrentContext();
        int windowWidth, windowHeight;
        int width, height;

        glfwGetWindowSize(handle, &windowWidth, &windowHeight);
        glfwGetFramebufferSize(handle, &width, &height);

        if (windowWidth <= 0 || windowHeight <= 0 || width <= 0 || height <= 0) {
            return false;
        }

        // Cursorul vine din fereastra, iar tabla se deseneaza in pixeli de framebuffer
        // Inversez axa Y ca originea sa fie in stanga jos
        float x = float(mouseX) * width / windowWidth;
        float y = height - float(mouseY) * height / windowHeight;

        glm::vec2 offset;
        float scale = GetViewportScale(width, height, offset);
        // Scot deplasarea si scalarea aplicate la desenare
        mouse = (glm::vec2(x, y) - offset) / scale;

        return true;
    }

    bool PointInRect(const glm::vec2& point, const glm::vec2& center, float width, float height)
    {
        float halfWidth = width / 2.0f;
        float halfHeight = height / 2.0f;

        return point.x >= center.x - halfWidth && point.x <= center.x + halfWidth
            && point.y >= center.y - halfHeight && point.y <= center.y + halfHeight;
    }

    // Scutul absoarbe cat poate din atac, iar restul se scade din viata
    void ApplyDamage(int damage, int& health, int& shield)
    {
        int absorbed = std::min(damage, shield);
        shield -= absorbed;
        health = std::max(0, health - (damage - absorbed));
    }
}

// Creez formele de baza o singura data si pornesc din meniul liderilor
void m1::Tema1::Init()
{
    GetCameraInput()->SetActive(false);

    colorShader = shaders.at("Color");
    colorLocation = colorShader->GetUniformLocation("color");

    std::vector<VertexFormat> vertices = {
        VertexFormat(glm::vec3(-0.5f, -0.5f, 0)),
        VertexFormat(glm::vec3( 0.5f, -0.5f, 0)),
        VertexFormat(glm::vec3( 0.5f,  0.5f, 0)),
        VertexFormat(glm::vec3(-0.5f,  0.5f, 0))
    };

    square = new Mesh("tema1_square");
    square->InitFromData(vertices, { 0, 1, 2, 0, 2, 3 });
    AddMeshToList(square);

    triangle = new Mesh("tema1_triangle");
    triangle->InitFromData({
        VertexFormat(glm::vec3(-0.5f, -0.5f, 0)),
        VertexFormat(glm::vec3( 0.5f, -0.5f, 0)),
        VertexFormat(glm::vec3( 0.0f,  0.5f, 0))
    }, { 0, 1, 2 });
    AddMeshToList(triangle);

    ResetMatch();
}

// Avansez animatiile si tura inainte sa desenez cadrul
void m1::Tema1::Update(float deltaTimeSeconds)
{
    int width, height;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);

    if (width <= 0 || height <= 0) {
        return;
    }

    ClearScreen(glm::vec3(0.05f, 0.05f, 0.10f));
    glViewport(0, 0, width, height);

    // Centrez spatiul logic fara sa-l deformez
    glm::vec2 offset;
    float scale = GetViewportScale(width, height, offset);
    glm::mat3 viewport = Translate(offset.x, offset.y) * Scale(scale, scale);
    // Trec din spatiul logic in pixeli, apoi din pixeli in coordonatele de afisare
    glm::mat4 projection = glm::ortho(0.0f, float(width), 0.0f, float(height)) * ToMat4(viewport);
    const glm::mat4 view(1.0f);

    colorShader->Use();
    glUniformMatrix4fv(colorShader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(colorShader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projection));

    // Suprapun formele in ordinea desenarii
    glDisable(GL_DEPTH_TEST);

    if (opponentLeader == Leader::None) {
        DrawLeaderMenu();
        glEnable(GL_DEPTH_TEST);
        return;
    }

    float blend = std::min(0.5f, 8.0f * deltaTimeSeconds);
    UpdateCardPositions(playerHand, blend, selectedCardIndex);
    UpdateCardPositions(opponentHand, blend);
    UpdateCardPositions(opponentField, blend);
    revealTime = std::max(0.0f, revealTime - deltaTimeSeconds);

    // Pauza incepe din cadrul urmator celui in care se aseaza cartile
    UpdateOpponentTurn(deltaTimeSeconds);
    UpdateCardPositions(playerField, blend);

    if (roundResult != GameResult::InProgress && CardsAtTargets(playerField) && CardsAtTargets(opponentField)) {
        DiscardField(playerField, playerUsedCards);
        DiscardField(opponentField, opponentUsedCards);
    }

    // Desenez cartile noi la pachet in primul cadru
    UpdateDealing(deltaTimeSeconds);
    DrawBoard();

    int opponentCardIndex = -1;

    if (opponentTurn == OpponentTurn::Moving || opponentTurn == OpponentTurn::Flipping) {
        opponentCardIndex = opponentPlayedIndex;
    }

    DrawCardRow(opponentField, true, boardCardScale, opponentCardIndex);
    DrawCardRow(playerField, true, boardCardScale);
    DrawOpponentHand();

    if (opponentCardIndex >= 0) {
        DrawOpponentCard();
    }

    DrawCardRow(playerHand, true, handCardScale, selectedCardIndex);

    if (selectedCardIndex >= 0) {
        DrawCard(playerHand[selectedCardIndex], true, handCardScale);
    }

    if (matchResult != GameResult::InProgress) {
        DrawGameResult(matchResult);
    } else if (roundResult != GameResult::InProgress) {
        DrawGameResult(roundResult);
    }

    glEnable(GL_DEPTH_TEST);
}

void m1::Tema1::ResetMatch()
{
    playerLeader = Leader::None;
    opponentLeader = Leader::None;
    playerLeaderUsed = false;

    playerHand.clear();
    opponentHand.clear();
    playerField.clear();
    opponentField.clear();
    playerUsedCards.clear();
    opponentUsedCards.clear();

    roundNumber = 1;
    playerCrystals = initialCrystals;
    opponentCrystals = initialCrystals;
    cardsDealt = 0;
    matchResult = GameResult::InProgress;
    ResetRound();

    glfwSetWindowTitle(glfwGetCurrentContext(), "Tema 1 - Gwent | Alege un lider | Doua clicuri pe aceeasi forma pentru start");
}

// Pastrez mainile, liderii si cristalele cand trec la alta runda
void m1::Tema1::ResetRound()
{
    pendingLeaderEffect = Leader::None;
    revealedOpponentCards.clear();
    revealTime = 0.0f;

    roundResult = GameResult::InProgress;
    playerPlayedIndex = -1;
    opponentPlayedIndex = -1;
    selectedCardIndex = -1;
    dragOffset = glm::vec2(0.0f);

    opponentTurn = OpponentTurn::Idle;
    opponentWaitTime = 0.0f;
    flipTime = 0.0f;

    playerHealth = maxHealth;
    opponentHealth = maxHealth;
    playerShield = 0;
    opponentShield = 0;

    playerWarHornPending = false;
    opponentWarHornPending = false;

    dealTime = 0.0f;
    dealingComplete = false;
}

void m1::Tema1::UpdateMatchTitle()
{
    std::string title = "Tema 1 - Gwent | Runda " + std::to_string(roundNumber) + "/" + std::to_string(maxRounds);

    if (roundResult != GameResult::InProgress) {
        GameResult result = roundResult;

        if (matchResult != GameResult::InProgress) {
            title += " | Meci: ";
            result = matchResult;
        } else {
            title += ": ";
        }

        if (result == GameResult::PlayerWon) {
            title += "Ai castigat";
        } else if (result == GameResult::OpponentWon) {
            title += "Adversarul a castigat";
        } else {
            title += "Remiza";
        }

        if (matchResult == GameResult::InProgress) {
            title += " | SPACE: runda urmatoare";
        }
    }

    title += " | R: restart";
    glfwSetWindowTitle(glfwGetCurrentContext(), title.c_str());
}

// Primul clic alege liderul, al doilea pe aceeasi forma porneste meciul
void m1::Tema1::SelectLeader(const glm::vec2& mouse)
{
    for (int i = 0; i < int(Leader::None); i++) {
        if (!PointInRect(mouse, GetLeaderMenuPosition(i), leaderTileSize, leaderTileSize)) {
            continue;
        }

        Leader leader = Leader(i);

        if (playerLeader == leader) {
            opponentLeader = Leader(std::rand() % int(Leader::None));
            UpdateMatchTitle();
        } else {
            playerLeader = leader;
            static const char* const names[] = { "Triunghi", "Patrat", "Romb", "Cruce", "Hexagon" };
            std::string title = "Tema 1 - Gwent | Lider ales: ";
            title += names[i];
            title += " | Clic pe acelasi lider pentru start";
            glfwSetWindowTitle(glfwGetCurrentContext(), title.c_str());
        }

        return;
    }
}

void m1::Tema1::ActivatePlayerLeader()
{
    if (playerLeaderUsed) {
        return;
    }

    // Unele abilitati se aplica imediat, celelalte asteapta rezolvarea turei
    switch (playerLeader) {
        case Leader::Triangle:
        case Leader::Diamond:
        case Leader::Hexagon:
            pendingLeaderEffect = playerLeader;
            break;

        case Leader::Square:
            if (!RevealOpponentCards()) {
                return;
            }
            break;

        case Leader::Cross:
            if (!DestroyStrongestEnemyMelee()) {
                return;
            }
            break;

        case Leader::None:
            return;
    }

    playerLeaderUsed = true;
}

bool m1::Tema1::RevealOpponentCards()
{
    if (opponentHand.empty()) {
        return false;
    }

    std::vector<int> availableIndices;

    for (int i = 0; i < int(opponentHand.size()); i++) {
        availableIndices.push_back(i);
    }

    int count = std::min(maxRevealedCards, int(availableIndices.size()));

    revealedOpponentCards.clear();

    for (int i = 0; i < count; i++) {
        int index = std::rand() % int(availableIndices.size());

        revealedOpponentCards.push_back(availableIndices[index]);
        availableIndices[index] = availableIndices.back();
        availableIndices.pop_back();
    }

    revealTime = revealDuration;

    return true;
}

bool m1::Tema1::DestroyStrongestEnemyMelee()
{
    int strongestIndex = -1;
    int strongestValue = 0;

    for (int i = 0; i < int(opponentField.size()); i++) {
        const Card& card = opponentField[i];

        if (card.lane == Lane::Melee && card.value > strongestValue) {
            strongestIndex = i;
            strongestValue = card.value;
        }
    }

    if (strongestIndex < 0) {
        return false;
    }

    opponentField[strongestIndex].value = 0;
    RemoveExhaustedCards(opponentField, opponentUsedCards, false);

    return true;
}

void m1::Tema1::UpdateDealing(float deltaTimeSeconds)
{
    if (dealingComplete) {
        return;
    }

    // Numarul cartilor impartite este cumulat pe tot meciul
    if (cardsDealt == initialHandSize + roundNumber - 1) {
        dealingComplete = CardsAtTargets(playerHand) && CardsAtTargets(opponentHand);
        return;
    }

    dealTime += deltaTimeSeconds;

    if (dealTime < dealInterval) {
        return;
    }

    static const Card playerDeck[initialHandSize + maxRounds - 1] = {
        { CardType::Damage, 5 }, { CardType::Heal, 3 },
        { CardType::Shield, 4 }, { CardType::FrostWeather, 3 },
        { CardType::FogWeather, 2 }, { CardType::RainWeather, 2 },
        { CardType::ClearWeather, 1 }, { CardType::Decoy, 2 },
        { CardType::Spy, 1 }, { CardType::WarHorn, 1 },
        { CardType::Scorch, 3 }, { CardType::Medic, 1 }
    };

    static const Card opponentDeck[initialHandSize + maxRounds - 1] = {
        { CardType::Shield, 3 }, { CardType::Damage, 4 },
        { CardType::Heal, 2 }, { CardType::FrostWeather, 1 },
        { CardType::Medic, 1 }, { CardType::ClearWeather, 2 },
        { CardType::Spy, 1 }, { CardType::Scorch, 3 },
        { CardType::FogWeather, 2 }, { CardType::RainWeather, 2 },
        { CardType::Decoy, 2 }, { CardType::WarHorn, 1 }
    };

    DealCard(playerHand, playerDeck[cardsDealt], playerSideY, playerHandY);
    DealCard(opponentHand, opponentDeck[cardsDealt], opponentSideY, opponentHandY);
    cardsDealt++;
    dealTime = 0.0f;
}

// Cartea porneste de la pachet, iar mana se recentreaza cu tot cu ea
void m1::Tema1::DealCard(std::vector<Card>& hand, Card card, float deckY, float handY)
{
    card.position = glm::vec2(deckX, deckY);
    hand.push_back(card);

    ArrangeCards(hand, handY);
}

float m1::Tema1::GetLaneY(Lane lane, bool playerSide)
{
    float offset = int(lane) * laneStep;

    if (playerSide) {
        return playerFieldY - offset;
    }

    return opponentFieldY + offset;
}

m1::Tema1::Lane m1::Tema1::GetAllowedLane(CardType type)
{
    if (type == CardType::Damage || type == CardType::FrostWeather) {
        return Lane::Melee;
    }

    if (type == CardType::Heal || type == CardType::FogWeather) {
        return Lane::Ranged;
    }

    if (type == CardType::Shield || type == CardType::RainWeather) {
        return Lane::Siege;
    }

    if (type == CardType::Decoy) {
        return Lane::None;
    }

    return Lane::Any;
}

bool m1::Tema1::CanPlaceInLane(const Card& card, Lane lane, const std::vector<Card>& field) const
{
    // Momeala poate fi plasata doar pe un rand unde are o tinta
    if (card.allowedLane != Lane::None) {
        return card.allowedLane == Lane::Any || card.allowedLane == lane;
    }

    for (const Card& target : field) {
        if (target.lane == lane) {
            return true;
        }
    }

    return false;
}

void m1::Tema1::ArrangeCards(std::vector<Card>& cards, float y)
{
    if (cards.empty()) {
        return;
    }

    float availableWidth = rowWidth - 0.24f;
    float gaps = float(cards.size() - 1);
    float availableSpan = availableWidth - cardWidth * handCardScale;
    float spacing = std::min((cardWidth + 0.12f) * handCardScale, availableSpan / std::max(1.0f, gaps));
    // Scad jumatate din distanta dintre prima si ultima carte ca sa centrez randul
    float firstX = centerX - gaps * spacing / 2.0f;

    for (size_t i = 0; i < cards.size(); i++) {
        cards[i].targetPosition = glm::vec2(firstX + float(i) * spacing, y);
    }
}

void m1::Tema1::ArrangeField(std::vector<Card>& field, bool playerSide)
{
    int counts[laneCount] = {};

    for (const Card& card : field) {
        counts[int(card.lane)]++;
    }

    for (int i = 0; i < laneCount; i++) {
        if (counts[i] == 0) {
            continue;
        }

        Lane lane = Lane(i);
        float y = GetLaneY(lane, playerSide);
        float gaps = float(counts[i] - 1);
        float availableSpan = fieldCardAreaWidth - cardWidth * boardCardScale;
        float spacing = std::min((cardWidth + 0.12f) * boardCardScale, availableSpan / std::max(1.0f, gaps));
        float firstX = centerX - gaps * spacing / 2.0f;
        int cardIndex = 0;

        // Asez cartile pe rand fara sa schimb indicii din vector
        for (Card& card : field) {
            if (card.lane == lane) {
                card.targetPosition = glm::vec2(firstX + cardIndex * spacing, y);
                cardIndex++;
            }
        }
    }
}

void m1::Tema1::UpdateCardPositions(std::vector<Card>& cards, float blend, int skippedIndex)
{
    for (int i = 0; i < int(cards.size()); i++) {
        if (i == skippedIndex) {
            continue;
        }

        Card& card = cards[i];
        card.position = glm::mix(card.position, card.targetPosition, blend);
        // Asez cartea exact la tinta ca sa se poata incheia animatia
        if (glm::length(card.targetPosition - card.position) < 0.005f) {
            card.position = card.targetPosition;
        }
    }
}

bool m1::Tema1::CardsAtTargets(const std::vector<Card>& cards) const
{
    for (const Card& card : cards) {
        if (card.position != card.targetPosition) {
            return false;
        }
    }

    return true;
}

bool m1::Tema1::CanPlayCard(const std::vector<Card>& hand, const std::vector<Card>& field) const
{
    for (const Card& card : hand) {
        if (card.type != CardType::Decoy || !field.empty()) {
            return true;
        }
    }

    return false;
}

void m1::Tema1::PlaceCard(std::vector<Card>& hand, std::vector<Card>& field, int handIndex, int fieldIndex, Lane lane, bool& warHornPending)
{
    // Momeala ocupa locul tintei, iar tinta revine in mana
    if (hand[handIndex].type == CardType::Decoy) {
        lane = field[fieldIndex].lane;
        std::swap(hand[handIndex], field[fieldIndex]);
        hand[handIndex].lane = Lane::None;
    } else {
        field.push_back(hand[handIndex]);
        hand.erase(hand.begin() + handIndex);
    }

    field[fieldIndex].lane = lane;
    ApplyWarHorn(field[fieldIndex], warHornPending);
}

void m1::Tema1::PlayOpponentCard()
{
    std::vector<int> playableIndices;

    for (int i = 0; i < int(opponentHand.size()); i++) {
        if (opponentHand[i].type != CardType::Decoy || !opponentField.empty()) {
            playableIndices.push_back(i);
        }
    }

    if (playableIndices.empty()) {
        ResolveTurnEffects();
        return;
    }

    int index = playableIndices[std::rand() % int(playableIndices.size())];
    Lane lane = opponentHand[index].allowedLane;
    opponentPlayedIndex = int(opponentField.size());

    if (opponentHand[index].type == CardType::Decoy) {
        opponentPlayedIndex = std::rand() % int(opponentField.size());
    } else if (lane == Lane::Any) {
        lane = Lane(std::rand() % laneCount);
    }

    revealTime = 0.0f;
    PlaceCard(opponentHand, opponentField, index, opponentPlayedIndex, lane, opponentWarHornPending);
    ArrangeCards(opponentHand, opponentHandY);
    ArrangeField(opponentField, false);

    opponentTurn = OpponentTurn::Moving;
}

// Adversarul asteapta, muta cartea si o intoarce inainte sa aplice efectele
void m1::Tema1::UpdateOpponentTurn(float deltaTimeSeconds)
{
    if (!dealingComplete || roundResult != GameResult::InProgress) {
        return;
    }

    if (opponentTurn == OpponentTurn::Idle && selectedCardIndex < 0 && !CanPlayCard(playerHand, playerField)) {
        if (!CanPlayCard(opponentHand, opponentField)) {
            CheckRoundOver();
            return;
        }

        opponentWaitTime = 0.0f;
        opponentTurn = OpponentTurn::Waiting;
    }

    if (opponentTurn == OpponentTurn::Waiting) {
        if (!CardsAtTargets(playerField)) {
            return;
        }

        if (!CanPlayCard(opponentHand, opponentField)) {
            ResolveTurnEffects();
            return;
        }

        opponentWaitTime += deltaTimeSeconds;

        if (opponentWaitTime >= opponentDelay) {
            PlayOpponentCard();
        }
    } else if (opponentTurn == OpponentTurn::Moving) {
        const Card& card = opponentField[opponentPlayedIndex];

        if (card.position == card.targetPosition) {
            flipTime = 0.0f;
            opponentTurn = OpponentTurn::Flipping;
        }
    } else if (opponentTurn == OpponentTurn::Flipping) {
        flipTime += deltaTimeSeconds;

        if (flipTime >= flipDuration) {
            ResolveTurnEffects();
        }
    }
}

// Bonusul de lider conteaza la efecte fara sa schimbe valoarea cartii
int m1::Tema1::GetEffectValue(const Card& card, Lane boostedLane)
{
    if (boostedLane != Lane::None && card.lane == boostedLane) {
        return card.value * 2;
    }

    return card.value;
}

// Scorch consuma un punct cand poate bloca efectul cartii jucate acum
bool m1::Tema1::ApplyScorch(std::vector<Card>& cards, int targetValue, Lane boostedLane)
{
    bool canceled = false;

    for (Card& card : cards) {
        if (card.type == CardType::Scorch && card.value > 0 && targetValue >= GetEffectValue(card, boostedLane)) {
            card.value--;
            canceled = true;
        }
    }

    return canceled;
}

// Cartile furate se adauga la final, dincolo de zona din care se poate fura in tura asta
bool m1::Tema1::ApplySpy(std::vector<Card>& cards, std::vector<Card>& hand, std::vector<Card>& targetHand, int targetCount)
{
    bool stolen = false;

    for (Card& card : cards) {
        if (targetCount == 0) {
            break;
        }

        if (card.type == CardType::Spy && card.value > 0 && !card.effectCanceled) {
            int index = std::rand() % targetCount;

            hand.push_back(targetHand[index]);
            targetHand.erase(targetHand.begin() + index);
            targetCount--;

            card.value--;
            stolen = true;
        }
    }

    return stolen;
}

void m1::Tema1::ApplyMedic(Card* card, std::vector<Card>& usedCards, std::vector<Card>& hand, float deckY, float handY)
{
    if (!card || card->type != CardType::Medic || card->value == 0 || card->effectCanceled) {
        return;
    }

    std::vector<int> eligibleIndices;

    for (int i = 0; i < int(usedCards.size()); i++) {
        if (!usedCards[i].recoveredByMedic) {
            eligibleIndices.push_back(i);
        }
    }

    if (eligibleIndices.empty()) {
        return;
    }

    int index = eligibleIndices[std::rand() % int(eligibleIndices.size())];
    Card recovered = usedCards[index];
    usedCards.erase(usedCards.begin() + index);

    // Refac valoarea initiala si consum Medic doar daca a recuperat o carte
    recovered.value = recovered.initialValue;
    recovered.recoveredByMedic = true;
    DealCard(hand, recovered, deckY, handY);
    card->value--;
}

// Scad valoarea doar cartilor care isi pot aplica efectul acum
int m1::Tema1::UseTemporaryCards(std::vector<Card>& cards, CardType type)
{
    int count = 0;

    for (Card& card : cards) {
        if (card.type == type && card.value > 0 && !card.effectCanceled) {
            card.value--;
            count++;
        }
    }

    return count;
}

bool m1::Tema1::IsLaneWeather(CardType type)
{
    return type == CardType::FrostWeather || type == CardType::FogWeather || type == CardType::RainWeather;
}

void m1::Tema1::UseLaneWeatherCards(std::vector<Card>& cards, int weatherCounts[])
{
    for (Card& card : cards) {
        if (IsLaneWeather(card.type) && card.value > 0 && !card.effectCanceled) {
            card.value--;
            weatherCounts[int(card.lane)]++;
        }
    }
}

void m1::Tema1::ApplyWarHorn(Card& card, bool& warHornPending)
{
    if (warHornPending) {
        card.value *= 2;
        warHornPending = false;
    }
}

void m1::Tema1::RemoveExhaustedCards(std::vector<Card>& cards, std::vector<Card>& usedCards, bool playerSide)
{
    const int oldSize = int(cards.size());

    // Sterg de la sfarsit ca sa nu sar peste carti cand se muta indicii
    for (int i = oldSize - 1; i >= 0; i--) {
        if (cards[i].value == 0) {
            usedCards.push_back(cards[i]);
            usedCards.back().lane = Lane::None;
            cards.erase(cards.begin() + i);
        }
    }

    if (int(cards.size()) != oldSize) {
        ArrangeField(cards, playerSide);
    }
}

int m1::Tema1::SumCardValues(const std::vector<Card>& cards, CardType type, Lane boostedLane) const
{
    int total = 0;

    for (const Card& card : cards) {
        if (card.type == type && card.value > 0 && !card.effectCanceled) {
            total += GetEffectValue(card, boostedLane);
        }
    }

    return total;
}

void m1::Tema1::ResolveTurnEffects()
{
    revealTime = 0.0f;
    Lane playerBoostedLane = Lane::None;
    Lane opponentBoostedLane = Lane::None;

    if (pendingLeaderEffect == Leader::Diamond) {
        playerBoostedLane = Lane::Melee;
        opponentBoostedLane = Lane::Melee;
    } else if (pendingLeaderEffect == Leader::Hexagon) {
        playerBoostedLane = Lane::Siege;
    }

    // Cartea jucata acum poate fi si in mijlocul randului
    Card* playerCard = nullptr;
    Card* opponentCard = nullptr;
    int playerValue = 0;
    int opponentValue = 0;

    if (playerPlayedIndex >= 0) {
        playerCard = &playerField[playerPlayedIndex];
        playerValue = GetEffectValue(*playerCard, playerBoostedLane);
    }
    if (opponentPlayedIndex >= 0) {
        opponentCard = &opponentField[opponentPlayedIndex];
        opponentValue = GetEffectValue(*opponentCard, opponentBoostedLane);
    }

    // Rezolv Scorch pentru ambele parti inainte sa marchez cartile anulate
    bool opponentCardCanceled = ApplyScorch(playerField, opponentValue, playerBoostedLane);
    bool playerCardCanceled = ApplyScorch(opponentField, playerValue, opponentBoostedLane);

    if (playerCard) {
        playerCard->effectCanceled = playerCardCanceled;
    }
    if (opponentCard) {
        opponentCard->effectCanceled = opponentCardCanceled;
    }

    // Schimbul s-a facut la plasare si costa un punct dupa comparatia cu Scorch
    if (playerCard && playerCard->type == CardType::Decoy) {
        playerCard->value--;
    }
    if (opponentCard && opponentCard->type == CardType::Decoy) {
        opponentCard->value--;
    }

    // Spionii aleg doar dintre cartile aflate in mana adversa la inceputul fazei
    int playerHandSize = int(playerHand.size());
    bool playerSpy = ApplySpy(playerField, playerHand, opponentHand, int(opponentHand.size()));
    bool opponentSpy = ApplySpy(opponentField, opponentHand, playerHand, playerHandSize);

    if (playerSpy || opponentSpy) {
        ArrangeCards(playerHand, playerHandY);
        ArrangeCards(opponentHand, opponentHandY);
    }

    // Clear Weather se aplica inaintea vremii si o poate opri pe ambele parti
    int playerClear = UseTemporaryCards(playerField, CardType::ClearWeather);
    int opponentClear = UseTemporaryCards(opponentField, CardType::ClearWeather);

    if (playerClear == 0 && opponentClear == 0 && pendingLeaderEffect != Leader::Triangle) {
        // Numar efectele pe rand pentru ambele parti inainte de a reduce valorile adverse
        int playerWeather[laneCount] = {};
        int opponentWeather[laneCount] = {};

        UseLaneWeatherCards(playerField, playerWeather);
        UseLaneWeatherCards(opponentField, opponentWeather);

        for (Card& card : playerField) {
            card.value = std::max(0, card.value - opponentWeather[int(card.lane)]);
        }

        for (Card& card : opponentField) {
            card.value = std::max(0, card.value - playerWeather[int(card.lane)]);
        }
    }

    // Medic cauta in cartile eliminate inainte de tura curenta
    ApplyMedic(playerCard, playerUsedCards, playerHand, playerSideY, playerHandY);
    ApplyMedic(opponentCard, opponentUsedCards, opponentHand, opponentSideY, opponentHandY);

    // Goarnele active pregatesc o singura dublare pentru tura urmatoare
    playerWarHornPending = (UseTemporaryCards(playerField, CardType::WarHorn) > 0 || playerWarHornPending) && !playerHand.empty();
    opponentWarHornPending = (UseTemporaryCards(opponentField, CardType::WarHorn) > 0 || opponentWarHornPending) && !opponentHand.empty();

    // Aplic scutul inainte de atac si vindec doar daca ambele parti au supravietuit
    playerShield += SumCardValues(playerField, CardType::Shield, playerBoostedLane);
    opponentShield += SumCardValues(opponentField, CardType::Shield, opponentBoostedLane);

    ApplyDamage(SumCardValues(playerField, CardType::Damage, playerBoostedLane), opponentHealth, opponentShield);
    ApplyDamage(SumCardValues(opponentField, CardType::Damage, opponentBoostedLane), playerHealth, playerShield);

    if (playerHealth > 0 && opponentHealth > 0) {
        playerHealth = std::min(maxHealth, playerHealth + SumCardValues(playerField, CardType::Heal, playerBoostedLane));
        opponentHealth = std::min(maxHealth, opponentHealth + SumCardValues(opponentField, CardType::Heal, opponentBoostedLane));
    }

    if (playerCard) {
        playerCard->effectCanceled = false;
    }

    if (opponentCard) {
        opponentCard->effectCanceled = false;
    }

    playerPlayedIndex = -1;
    opponentPlayedIndex = -1;
    // Sterg abia dupa ultima folosire a pointerilor catre cartile jucate
    RemoveExhaustedCards(playerField, playerUsedCards, true);
    RemoveExhaustedCards(opponentField, opponentUsedCards, false);

    pendingLeaderEffect = Leader::None;
    opponentTurn = OpponentTurn::Idle;

    CheckRoundOver();
}

void m1::Tema1::CheckRoundOver()
{
    if (playerHealth > 0 && opponentHealth > 0 && (CanPlayCard(playerHand, playerField) || CanPlayCard(opponentHand, opponentField))) {
        return;
    }

    if (playerHealth > opponentHealth) {
        roundResult = GameResult::PlayerWon;
        opponentCrystals--;
    } else if (opponentHealth > playerHealth) {
        roundResult = GameResult::OpponentWon;
        playerCrystals--;
    } else {
        roundResult = GameResult::Draw;
    }

    // Doua runde castigate decid meciul, iar dupa a treia runda poate ramane remiza
    if (opponentCrystals == 0) {
        matchResult = GameResult::PlayerWon;
    } else if (playerCrystals == 0) {
        matchResult = GameResult::OpponentWon;
    } else if (roundNumber == maxRounds) {
        matchResult = GameResult::Draw;
    }

    UpdateMatchTitle();
}

void m1::Tema1::DiscardField(std::vector<Card>& field, std::vector<Card>& usedCards)
{
    // Medic poate recupera si cartile stranse la sfarsitul unei runde
    for (Card& card : field) {
        card.lane = Lane::None;
        usedCards.push_back(card);
    }

    field.clear();
}

void m1::Tema1::OnKeyPress(int key, int)
{
    if (key == GLFW_KEY_R) {
        ResetMatch();
    } else if (key == GLFW_KEY_SPACE && roundResult != GameResult::InProgress && matchResult == GameResult::InProgress
               && playerField.empty() && opponentField.empty() && CardsAtTargets(playerHand) && CardsAtTargets(opponentHand)) {
        roundNumber++;
        ResetRound();
        UpdateMatchTitle();
    }
}

void m1::Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int)
{
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT)) {
        return;
    }

    glm::vec2 mouse;

    if (!MouseToLogic(mouseX, mouseY, mouse)) {
        return;
    }

    if (opponentLeader == Leader::None) {
        SelectLeader(mouse);
        return;
    }

    if (!dealingComplete || roundResult != GameResult::InProgress || selectedCardIndex >= 0 || opponentTurn != OpponentTurn::Idle) {
        return;
    }

    if (PointInRect(mouse, glm::vec2(deckX, playerHandY), leaderPanelWidth, leaderPanelHeight)) {
        ActivatePlayerLeader();
        return;
    }

    // Caut dinspre ultima carte desenata si pastrez locul unde am prins-o
    for (int i = int(playerHand.size()) - 1; i >= 0; i--) {
        const Card& card = playerHand[i];

        if (PointInRect(mouse, card.position, cardWidth * handCardScale, cardHeight * handCardScale)) {
            selectedCardIndex = i;
            dragOffset = card.position - mouse;
            return;
        }
    }
}

void m1::Tema1::OnMouseMove(int mouseX, int mouseY, int, int)
{
    if (selectedCardIndex < 0) {
        return;
    }

    glm::vec2 mouse;

    if (MouseToLogic(mouseX, mouseY, mouse)) {
        playerHand[selectedCardIndex].position = mouse + dragOffset;
    }
}

void m1::Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int)
{
    if (!IS_BIT_SET(button, GLFW_MOUSE_BUTTON_LEFT) || selectedCardIndex < 0) {
        return;
    }

    int handIndex = selectedCardIndex;
    selectedCardIndex = -1;

    glm::vec2 mouse;

    if (!MouseToLogic(mouseX, mouseY, mouse)) {
        return;
    }

    const Card& card = playerHand[handIndex];
    Lane lane = Lane::None;

    for (int i = 0; i < laneCount; i++) {
        Lane candidate = Lane(i);

        glm::vec2 center(centerX, GetLaneY(candidate, true));

        if (PointInRect(mouse, center, rowWidth, laneHeight) && CanPlaceInLane(card, candidate, playerField)) {
            lane = candidate;
            break;
        }
    }
    // La un drop invalid, cartea pastreaza tinta din mana si revine singura
    if (lane == Lane::None) {
        return;
    }

    int fieldIndex = int(playerField.size());

    if (card.type == CardType::Decoy) {
        // In caz de suprapunere aleg cartea desenata deasupra
        fieldIndex = -1;

        for (int i = int(playerField.size()) - 1; i >= 0; i--) {
            const Card& target = playerField[i];

            if (target.lane == lane && PointInRect(mouse, target.position, cardWidth * boardCardScale, cardHeight * boardCardScale)) {
                fieldIndex = i;
                break;
            }
        }

        if (fieldIndex < 0) {
            return;
        }
    }

    PlaceCard(playerHand, playerField, handIndex, fieldIndex, lane, playerWarHornPending);
    ArrangeCards(playerHand, playerHandY);
    ArrangeField(playerField, true);

    playerPlayedIndex = fieldIndex;
    opponentWaitTime = 0.0f;
    opponentTurn = OpponentTurn::Waiting;
}

void m1::Tema1::DrawShape(Mesh* mesh, float x, float y, float width, float height,
                         const glm::vec3& color, float angle)
{
    // Modelul aseaza forma local, apoi o muta si o roteste odata cu cartea
    glm::mat4 model = cardTransform * ToMat4(Translate(x, y) * Rotate(angle) * Scale(width, height));

    glUniformMatrix4fv(colorShader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(model));
    glUniform3fv(colorLocation, 1, glm::value_ptr(color));
    mesh->Render();
}

void m1::Tema1::DrawRect(float x, float y, float width, float height, const glm::vec3& color)
{
    DrawShape(square, x, y, width, height, color);
}

void m1::Tema1::DrawPanel(float x, float y, float width, float height,
                         const glm::vec3& border, const glm::vec3& fill)
{
    DrawRect(x, y, width, height, border);
    DrawRect(x, y, width - 0.06f, height - 0.06f, fill);
}

void m1::Tema1::DrawLeaderMenu()
{
    const float leaderSize = 1.10f;
    const float highlightScale = 1.15f;
    const glm::vec3 highlightColor(0.10f, 0.40f, 1.00f);

    DrawRect(centerX, logicHeight / 2.0f, 11.4f, 2.55f, ink);

    for (int i = 0; i < int(Leader::None); i++) {
        Leader leader = Leader(i);
        glm::vec2 position = GetLeaderMenuPosition(i);

        DrawPanel(position.x, position.y, leaderTileSize, leaderTileSize, gold, ink);

        if (leader == playerLeader) {
            DrawLeader(leader, position.x, position.y, leaderSize * highlightScale, highlightColor);
        }

        DrawLeader(leader, position.x, position.y, leaderSize, leaderColors[i]);
    }
}

void m1::Tema1::DrawLeader(Leader leader, float x, float y, float size, const glm::vec3& color)
{
    switch (leader) {
        case Leader::Triangle:
            DrawShape(triangle, x, y, size, size, color);
            break;

        case Leader::Square:
            DrawRect(x, y, size, size, color);
            break;

        case Leader::Diamond:
            DrawShape(square, x, y, size * 0.70f, size * 0.70f, color, glm::radians(45.0f));
            break;

        case Leader::Cross:
            DrawRect(x, y, size, size * 0.36f, color);
            DrawRect(x, y, size * 0.36f, size, color);
            break;

        case Leader::Hexagon:
            DrawRect(x, y, size, size * 0.50f, color);
            DrawShape(triangle, x, y + size * 0.375f, size, size * 0.25f, color);
            DrawShape(triangle, x, y - size * 0.375f, size, size * 0.25f, color, glm::radians(180.0f));
            break;

        case Leader::None:
            break;
    }
}

void m1::Tema1::DrawBoard()
{
    float middleY = logicHeight / 2.0f;
    DrawRect(centerX, middleY, 15.5f, 8.5f, ink);

    DrawSide(opponentHandY, false, opponentSideY, opponentHealth, opponentShield, opponentAccent);
    DrawSide(playerHandY, true, playerSideY, playerHealth, playerShield, playerAccent);

    DrawRect(centerX, middleY, 14.8f, 0.035f, gold * 0.7f);
}

void m1::Tema1::DrawGameResult(GameResult result)
{
    float y = logicHeight / 2.0f;

    if (result == GameResult::Draw) {
        DrawPanel(centerX, y, 2.20f, 0.48f, gold, ink);
        DrawRect(centerX, y + 0.055f, 0.30f, 0.045f, ivory);
        DrawRect(centerX, y - 0.055f, 0.30f, 0.045f, ivory);
        return;
    }

    // Sageata indica jumatatea castigatorului
    glm::vec3 accent;
    float direction;
    float angle;

    if (result == GameResult::PlayerWon) {
        accent = playerAccent;
        direction = -1.0f;
        angle = glm::radians(180.0f);
    } else {
        accent = opponentAccent;
        direction = 1.0f;
        angle = 0.0f;
    }

    DrawPanel(centerX, y, 2.20f, 0.48f, accent, ink);
    DrawRect(centerX, y - direction * 0.055f, 0.085f, 0.16f, accent);
    DrawShape(triangle, centerX, y + direction * 0.065f, 0.32f, 0.19f, accent, angle);
}

void m1::Tema1::DrawSide(float handY, bool playerSide, float sideY, int health, int shield, const glm::vec3& accent)
{
    DrawRect(centerX, sideY, 15.1f, 4.0f, accent * 0.16f);
    DrawPanel(centerX, handY, rowWidth, 1.30f, accent * 0.44f, ink);

    for (int i = 0; i < laneCount; i++) {
        Lane lane = Lane(i);
        float y = GetLaneY(lane, playerSide);
        float border = 0.58f;
        float fill = 0.24f - i * 0.04f;

        if (playerSide && selectedCardIndex >= 0 && CanPlaceInLane(playerHand[selectedCardIndex], lane, playerField)) {
            border = 1.0f;
            fill = 0.60f;
        }

        DrawPanel(centerX, y, rowWidth, laneHeight, accent * border, accent * fill);

        for (int j = 0; j <= i; j++) {
            DrawRect(2.43f, y + (j - i * 0.5f) * 0.12f, 0.24f, 0.055f, accent);
        }
    }

    float statusX = logicWidth - deckX;
    float healthX = statusX - 0.29f;
    float shieldX = statusX + 0.31f;
    const glm::vec3 shieldColor(0.30f, 0.55f, 0.90f);

    DrawPanel(statusX, sideY, 1.34f, 3.16f, accent * 0.42f, ink);
    DrawRect(healthX, sideY + 1.22f, 0.10f, 0.32f, accent);
    DrawRect(healthX, sideY + 1.22f, 0.32f, 0.10f, accent);

    for (int i = 0; i < health; i++) {
        float y = sideY - 1.20f + i * 0.22f;
        DrawRect(healthX, y, 0.55f, 0.13f, accent);
    }

    DrawCardSymbol(CardType::Shield, shieldX, sideY + 1.22f);

    // Ingustez coloanele daca rezerva de scut nu mai incape in panou
    const int shieldRows = 20;
    int shieldColumns = std::max(3, (shield + shieldRows - 1) / shieldRows);
    float shieldStep = 0.48f / shieldColumns;

    for (int i = 0; i < shield; i++) {
        float x = shieldX - 0.16f + (i / shieldRows) * shieldStep;
        float y = sideY - 1.20f + (i % shieldRows) * 0.11f;
        DrawRect(x, y, shieldStep * 0.75f, 0.075f, shieldColor);
    }

    DrawPanel(deckX, sideY, 1.34f, 1.64f, accent * 0.42f, ink);
    DrawDeck(deckX, sideY);

    Leader leader = opponentLeader;
    int crystals = opponentCrystals;

    if (playerSide) {
        leader = playerLeader;
        crystals = playerCrystals;
    }

    DrawPanel(deckX, handY, leaderPanelWidth, leaderPanelHeight, accent * 0.42f, ink);

    if (leader != Leader::None) {
        glm::vec3 color = leaderColors[int(leader)];

        if (playerSide && playerLeaderUsed) {
            color = glm::vec3(0.50f, 0.50f, 0.50f);
        }

        DrawLeader(leader, deckX, handY, 0.74f, color);
    }

    const glm::vec3 crystalBorder(0.25f, 0.70f, 0.90f);
    const glm::vec3 crystalFill(0.65f, 0.95f, 1.00f);

    for (int i = 0; i < crystals; i++) {
        float x = deckX - 0.50f;
        float y = handY + 0.20f - i * 0.40f;

        DrawShape(square, x, y, 0.16f, 0.16f, crystalBorder, glm::radians(45.0f));
        DrawShape(square, x, y, 0.09f, 0.09f, crystalFill, glm::radians(45.0f));
    }
}

void m1::Tema1::DrawCardRow(const std::vector<Card>& cards, bool faceUp, float scale, int skippedIndex)
{
    for (int i = 0; i < int(cards.size()); i++) {
        if (i == skippedIndex) {
            continue;
        }

        DrawCard(cards[i], faceUp, scale);
    }
}

void m1::Tema1::DrawCard(const Card& card, bool faceUp, float scale)
{
    // Scalez toate formele in jurul centrului cartii
    cardTransform = ToMat4(Translate(card.position.x, card.position.y) * Scale(scale, scale));

    if (faceUp) {
        DrawCardFace(card, 0.0f, 0.0f);
    } else {
        DrawCardBack(0.0f, 0.0f);
    }

    cardTransform = glm::mat4(1.0f);
}

void m1::Tema1::DrawOpponentHand()
{
    for (int i = 0; i < int(opponentHand.size()); i++) {
        bool faceUp = revealTime > 0.0f && std::find(revealedOpponentCards.begin(), revealedOpponentCards.end(), i) != revealedOpponentCards.end();
        DrawCard(opponentHand[i], faceUp, handCardScale);
    }
}

void m1::Tema1::DrawOpponentCard()
{
    const Card& card = opponentField[opponentPlayedIndex];
    if (opponentTurn == OpponentTurn::Moving) {
        DrawCard(card, false, boardCardScale);
        return;
    }

    float progress = flipTime / flipDuration;
    float angle = glm::radians(180.0f) * progress;
    cardTransform = ToMat4(Translate(card.position.x, card.position.y)) * RotateOY(angle) * ToMat4(Scale(boardCardScale, boardCardScale));

    if (progress < 0.5f) {
        DrawCardBack(0.0f, 0.0f);
    } else {
        // Oglindesc fata pe X ca simbolul sa nu apara invers
        cardTransform *= ToMat4(Scale(-1.0f, 1.0f));
        DrawCardFace(card, 0.0f, 0.0f);
    }

    cardTransform = glm::mat4(1.0f);
}

void m1::Tema1::DrawDeck(float x, float y)
{
    cardTransform = ToMat4(Translate(x, y) * Scale(handCardScale, handCardScale));
    DrawCardBack(0.07f, -0.15f);
    DrawCardBack(0.035f, -0.075f);
    DrawCardBack(0.0f, 0.0f);
    cardTransform = glm::mat4(1.0f);
}

void m1::Tema1::DrawCardBack(float x, float y)
{
    const glm::vec3 back(0.15f, 0.20f, 0.30f);

    DrawPanel(x, y, cardWidth, cardHeight, gold, back);

    DrawShape(square, x, y, 0.40f, 0.40f, gold, glm::radians(45.0f));
}

void m1::Tema1::DrawCardFace(const Card& card, float x, float y)
{
    glm::vec3 body;
    switch (card.type) {
        case CardType::Damage:
            body = glm::vec3(0.80f, 0.25f, 0.25f);
            break;

        case CardType::Heal:
            body = glm::vec3(0.30f, 0.70f, 0.40f);
            break;

        case CardType::Shield:
            body = glm::vec3(0.30f, 0.55f, 0.90f);
            break;

        case CardType::Scorch:
            body = glm::vec3(0.65f, 0.40f, 0.80f);
            break;

        case CardType::FrostWeather:
            body = glm::vec3(0.95f, 0.95f, 1.00f);
            break;

        case CardType::FogWeather:
            body = glm::vec3(0.60f, 0.65f, 0.65f);
            break;

        case CardType::RainWeather:
            body = glm::vec3(0.45f, 0.45f, 0.80f);
            break;

        case CardType::ClearWeather:
            body = glm::vec3(0.95f, 0.75f, 0.25f);
            break;

        case CardType::Spy:
            body = glm::vec3(0.15f, 0.15f, 0.15f);
            break;

        case CardType::WarHorn:
            body = glm::vec3(0.95f, 0.50f, 0.15f);
            break;

        case CardType::Medic:
            body = glm::vec3(0.35f, 0.75f, 0.75f);
            break;

        case CardType::Decoy:
            body = glm::vec3(0.90f, 0.55f, 0.70f);
            break;
    }

    DrawPanel(x, y, cardWidth, cardHeight, gold, body);

    float badgeSize;
    float angle;
    if (IsLaneWeather(card.type) || card.type == CardType::Scorch || card.type == CardType::ClearWeather
        || card.type == CardType::Spy || card.type == CardType::WarHorn || card.type == CardType::Medic
        || card.type == CardType::Decoy) {
        badgeSize = 0.46f;
        angle = glm::radians(45.0f);
    } else {
        badgeSize = 0.58f;
        angle = 0.0f;
    }

    DrawShape(square, x - 0.10f, y, badgeSize, badgeSize, ink, angle);
    DrawCardSymbol(card.type, x - 0.10f, y);

    float valueX = x + 0.36f;

    if (card.value > 10) {
        int columns = (card.value - 1) / 10 + 1;
        float span = std::min((columns - 1) * 0.10f, 0.20f);
        float columnStep = span / (columns - 1);
        float firstX = valueX - span / 2.0f;

        DrawRect(valueX, y, std::max(0.18f, span + 0.06f), 1.20f, ink);

        // Limitez fiecare coloana la zece marcaje ca sa pastrez distanta pe verticala
        for (int column = 0; column < columns; column++) {
            int count = std::min(10, card.value - column * 10);
            float markerX = firstX + column * columnStep;
            float top = y + (count - 1) * 0.05f;

            for (int i = 0; i < count; i++) {
                DrawRect(markerX, top - i * 0.10f, columnStep * 0.50f, 0.05f, ivory);
            }
        }

        return;
    }

    DrawRect(valueX, y, 0.18f, 1.20f, ink);

    if (card.value > 0) {
        float step = std::min(0.18f, 1.0f / card.value);
        float top = y + (card.value - 1) * step / 2.0f;

        for (int i = 0; i < card.value; i++) {
            DrawRect(valueX, top - i * step, 0.10f, step * 0.50f, ivory);
        }
    }
}

// Compun simbolurile din aceleasi doua forme, iar dimensiunile sunt locale cartii
void m1::Tema1::DrawCardSymbol(CardType type, float x, float y)
{
    switch (type) {
        case CardType::Damage:
            DrawShape(triangle, x, y + 0.05f, 0.15f, 0.40f, ivory);
            DrawRect(x, y - 0.10f, 0.25f, 0.05f, ivory);
            break;

        case CardType::Heal:
            DrawRect(x, y, 0.11f, 0.35f, ivory);
            DrawRect(x, y, 0.35f, 0.11f, ivory);
            break;

        case CardType::Shield:
            DrawRect(x, y + 0.07f, 0.28f, 0.17f, ivory);
            DrawShape(triangle, x, y - 0.09f, 0.28f, 0.16f, ivory, glm::radians(180.0f));
            break;

        case CardType::Scorch:
            DrawShape(triangle, x - 0.05f, y + 0.05f, 0.15f, 0.30f, ivory);
            DrawShape(triangle, x + 0.05f, y, 0.15f, 0.20f, ivory, glm::radians(-20.0f));
            break;

        case CardType::FrostWeather:
            for (int i = 0; i < 3; i++) {
                DrawShape(square, x, y, 0.36f, 0.042f, ivory, glm::radians(60.0f * i));
            }
            break;

        case CardType::FogWeather:
            DrawRect(x, y + 0.09f, 0.23f, 0.045f, ivory);
            DrawRect(x, y, 0.35f, 0.045f, ivory);
            DrawRect(x, y - 0.09f, 0.23f, 0.045f, ivory);
            break;

        case CardType::RainWeather:
            for (int i = 0; i < 3; i++) {
                DrawShape(square, x + (i - 1) * 0.11f, y + (1 - i) * 0.035f, 0.042f, 0.19f, ivory, glm::radians(-25.0f));
            }
            break;

        case CardType::ClearWeather:
            DrawShape(square, x, y, 0.35f, 0.05f, ivory, glm::radians(45.0f));
            DrawShape(square, x, y, 0.35f, 0.05f, ivory, glm::radians(-45.0f));
            DrawShape(square, x, y, 0.15f, 0.15f, ivory, glm::radians(45.0f));
            break;

        case CardType::Spy:
            DrawShape(triangle, x, y + 0.045f, 0.34f, 0.10f, ivory);
            DrawShape(triangle, x, y - 0.045f, 0.34f, 0.10f, ivory, glm::radians(180.0f));
            DrawRect(x, y, 0.075f, 0.12f, ink);
            break;

        case CardType::WarHorn:
            DrawShape(triangle, x + 0.06f, y, 0.25f, 0.22f, ivory, glm::radians(90.0f));
            DrawRect(x - 0.09f, y, 0.15f, 0.065f, ivory);
            DrawRect(x + 0.17f, y, 0.045f, 0.27f, ivory);
            break;

        case CardType::Medic:
            DrawShape(square, x, y, 0.26f, 0.26f, ivory, glm::radians(45.0f));
            DrawRect(x, y, 0.055f, 0.21f, ink);
            DrawRect(x, y, 0.21f, 0.055f, ink);
            break;

        case CardType::Decoy:
            DrawRect(x - 0.05f, y - 0.05f, 0.20f, 0.25f, gold);
            DrawRect(x + 0.05f, y + 0.05f, 0.20f, 0.25f, ivory);
            break;
    }
}
