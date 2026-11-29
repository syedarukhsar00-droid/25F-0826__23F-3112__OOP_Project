#pragma once
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
enum GameState {
    STATE_MENU,
    STATE_PLAYING,
    STATE_WON,
    STATE_LOST,
    STATE_EXIT
};
enum MenuChoice {
    MENU_NEW_GAME = 1,
    MENU_LEADERBOARD = 2,
    MENU_ABOUT = 3,
    MENU_RULES = 4,
    MENU_EXIT = 5
};
enum WordRow {
    WORD_ROW_1 = 1,
    WORD_ROW_2 = 2
};
struct Tile {
    char tileLetter;
    bool filled;
};
struct Clue {
    char clueLetter;
    int cluePosition;
    WordRow clueRow;
};
struct RowLetterTracker {
    char letter;
    int row1Collected;
    int row1Placed;
    int row2Collected;
    int row2Placed;
};
struct Location {
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;
    char roleLetters[7];
};
struct CulpritClueSet {
    std::string culpritRole;
    std::string word1;
    std::string word2;
};
struct GameRules {
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
};
struct ScoreEntry {
    string detectiveName;
   string result;
    int credibility;
    int turnsLeft;
    string culprit;
    string date;
};
template <typename T>
class DynamicArray {
private:
    T* data;
    int currentSize;
    int currentCapacity;
    void resize(int newCapacity);

public:
    DynamicArray();
    DynamicArray(int initialCapacity);
    DynamicArray(const DynamicArray<T>& other);
    DynamicArray<T>& operator=(const DynamicArray<T>& other);
    ~DynamicArray();

    void add(const T& item);
    T& at(int index);
    const T& at(int index) const;
    void removeAt(int index);
    int size() const;
    int capacity() const;
    void clear();
};
class HeistException {
protected:
    string message;
    bool countsAsWrongWord;

public:
    explicit HeistException(const std::string& msg, bool wrongWord = false);
    virtual ~HeistException();
    virtual std::string getMessage() const;
    bool isWrongWordPenalty() const;
};
class FileErrorException : public HeistException {
public:
    explicit FileErrorException(const std::string& msg);
};
class InvalidMenuChoiceException : public HeistException {
public:
    explicit InvalidMenuChoiceException(const string& msg);
};
class InvalidLocationException : public HeistException {
public:
    explicit InvalidLocationException(const string& msg);
};
class InvalidInterviewException : public HeistException {
public:
    explicit InvalidInterviewException(const string& msg);
};
class InvalidBoardPositionException : public HeistException {
public:
    explicit InvalidBoardPositionException(const string& msg);
};
class DuplicateTileException : public HeistException {
public:
    explicit DuplicateTileException(const string& msg);
};
class IncorrectWordException : public HeistException {
public:
    explicit IncorrectWordException(const 
        string& msg);
};
class InvalidAccusationException : public HeistException {
public:
    explicit InvalidAccusationException(const string& msg);
};
class EvidenceSource {
protected:
    string sourceLabel;

public:
    explicit EvidenceSource(const string& label);
    virtual ~EvidenceSource();
    string getSourceLabel() const;
    virtual string describeEvidence() const = 0;
};

class RoomEvidencePath : virtual public EvidenceSource {
protected:
    int roomClueCount;

public:
    RoomEvidencePath();
    virtual ~RoomEvidencePath();
    void recordRoomClue();
    int getRoomClueCount() const;
    string describeEvidence() const override;
};
class InterviewEvidencePath : virtual public EvidenceSource {
protected:
    int interviewClueCount;

public:
    InterviewEvidencePath();
    virtual ~InterviewEvidencePath();
    void recordInterviewClue();
    int getInterviewClueCount() const;
    string describeEvidence() const override;
};

class CaseEvidenceTracker : public RoomEvidencePath, public InterviewEvidencePath {
public:
    CaseEvidenceTracker();
    ~CaseEvidenceTracker() override;
    string describeEvidence() const override;
};
class Character {
protected:
    string name;
    string role;
    string nationality;
    int w2Pos;
    bool isCulprit;
    bool interviewed;
    char roleLetters[7]; 

public:
    Character(const string& charName, const string& charRole,
        const string& charNat, int pos, bool culpritFlag,
        const char letters[7]);
    virtual ~Character();

    string getName() const;
   string getRole() const;
   string getNationality() const;
    int getW2Pos() const;
    bool getIsCulprit() const;
    void setIsCulprit(bool val);
    bool isInterviewed() const;
    void setInterviewed(bool val);
    char getLetterForRole(const string& targetRole) const;

    virtual void giveStatement() const = 0;
    virtual string getRoleHint() const = 0;
};
class VictimCharacter : public Character {
public:
    VictimCharacter(const std::string& charName, const std::string& charRole,
        const string& charNat, int pos, bool culpritFlag,
        const char letters[7]);
    ~VictimCharacter() override;

    void giveStatement() const override;
    string getRoleHint() const override;
};
class SuspectCharacter : public Character {
public:
    SuspectCharacter(const std::string& charName, const std::string& charRole,
        const std::string& charNat, int pos, bool culpritFlag,
        const char letters[7]);
    ~SuspectCharacter() override;

    void giveStatement() const override;
    string getRoleHint() const override;
};

class HouseholdSuspect : public SuspectCharacter {
private:
    string dutyArea;

public:
    HouseholdSuspect(const string& charName, const string& charRole,
        const string& charNat, int pos, bool culpritFlag,
        const char letters[7], const string& area);
    ~HouseholdSuspect() override;

    string getDutyArea() const;
    void giveStatement() const override;
};
class Detective {
private:
    string name;
    int credibility;
    int turnsRemaining;
    DynamicArray<Clue> collectedClues;
    RowLetterTracker letterTracker[26];
    int letterIndex(char ch) const;

public:
    Detective();
    Detective(const string& detName, int startCredibility, int maxTurns);
    Detective(const Detective& other);
    Detective& operator=(const Detective& other);
    ~Detective();

    string getName() const;
    void setName(const std::string& detName);
    int getCredibility() const;
    int getTurnsRemaining() const;
    void consumeTurn(int count = 1);
    void addClue(const Clue& clue);
    const DynamicArray<Clue>& getClues() const;

    bool hasUnusedLetterForRow(WordRow row, char letter) const;
    bool matchesCollectedCluePosition(WordRow row, int position, char letter) const;
    void markLetterUsed(WordRow row, char letter);
    void releaseLetter(WordRow row, char letter);
    void displayCollectedClues() const;

    Detective& operator+=(int delta);
    bool operator==(const Detective& other) const;

    friend void printDetectiveSummary(const Detective& det);
};

class Cottage {
private:
    Location** locations;
    int locationCount;
    int locationCapacity;

    void freeLocations();

public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    void addLocation(const Location& loc);
    int getLocationCount() const;
    Location* getLocation(int index);
    const Location* getLocation(int index) const;
    void displayLocations() const;
};

class ScrabbleBoard {
private:
    Tile* row1Tiles;
    int row1Length;
    Tile* row2Tiles;
    int row2Length;

    void allocateRows();

    void freeRows();

public:
    ScrabbleBoard();
    ScrabbleBoard(const ScrabbleBoard& other);
    ScrabbleBoard& operator=(const ScrabbleBoard& other);
    ~ScrabbleBoard();

    void resetBoard();
    void placeLetter(WordRow row, int position, char letter);
    bool isTileFilled(WordRow row, int position) const;
    string extractWord(WordRow row) const;

    friend ostream& operator<<(ostream& os, const ScrabbleBoard& board);
};

class GameEngine {
private:
    static GameEngine* instance;

    GameState currentState;
    GameRules rules;
    Detective detective;
    Cottage cottage;
    ScrabbleBoard board;
    CaseEvidenceTracker evidenceTracker;

    DynamicArray<Character*> characters;
    DynamicArray<CulpritClueSet> clueSets;
    DynamicArray<ScoreEntry> leaderboard;

    string culpritRole;
    string culpritName;
    string targetWord1;
    string targetWord2;
    bool wordsVerified;
    unsigned int prngState;

    GameEngine();
    GameEngine(const GameEngine&) = delete;
    GameEngine& operator=(const GameEngine&) = delete;

    void clearCharacters();
unsigned int nextPseudoRandom(const string& detName);

    int roleToIndex(const string& roleName) const;

    void loadRules();

    void loadCharacters();

    void loadLocations();

    void loadClueSets();

    void loadLeaderboard();

    bool saveLeaderboardEntry(const string& resultStr) const;

    void selectCulpritAndWords(const string& detName);

    void displayMainMenu() const;
    void displayAbout() const;
    void displayRules() const;
    void displayLeaderboard() const;
    void runNewGame();
    void investigationLoop();
    void handleVisitLocation();
    void handleInterviewCharacter();
    void handlePlaceTile();
    void handleVerifyWords();
    void handleAccusation();
    void displayFinalOutcome(bool won) const;

public:
    ~GameEngine();
    static GameEngine& getInstance();
    void run();
};
bool tryParseInt(const string& text, int& outValue);
bool isValidDetectiveName(const string& candidate);
bool isValidDateInput(const string& dateStr);
int mapRoleColumnIndex(const string& roleLabel);
char toUpperAscii(char ch);
