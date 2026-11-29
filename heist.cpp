#include "heist.h"
#include<string>
template <typename T>
void DynamicArray<T>::resize(int newCapacity) {
    if (newCapacity < 1) {
        newCapacity = 1;
    }
    T* newData = new T[newCapacity];
    int copyCount = (currentSize < newCapacity) ? currentSize : newCapacity;
    for (int i = 0; i < copyCount; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    currentCapacity = newCapacity;
    currentSize = copyCount;
}
template <typename T>
DynamicArray<T>::DynamicArray() : data(nullptr), currentSize(0), currentCapacity(4) {
    data = new T[currentCapacity];
}
template <typename T>
DynamicArray<T>::DynamicArray(int initialCapacity)
    : data(nullptr), currentSize(0), currentCapacity(initialCapacity > 0 ? initialCapacity : 1) {
    data = new T[currentCapacity];
}
template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray<T>& other)
    : data(nullptr), currentSize(other.currentSize), currentCapacity(other.currentCapacity) {
    data = new T[currentCapacity];
    for (int i = 0; i < currentSize; ++i) {
        data[i] = other.data[i];
    }
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& other) {
    if (this != &other) {
        delete[] data;
        currentSize = other.currentSize;
        currentCapacity = other.currentCapacity;
        data = new T[currentCapacity];
        for (int i = 0; i < currentSize; ++i) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

template <typename T>
DynamicArray<T>::~DynamicArray() {
    delete[] data;
    data = nullptr;
}

template <typename T>
void DynamicArray<T>::add(const T& item) {
    if (currentSize >= currentCapacity) {
        resize(currentCapacity * 2);
    }
    data[currentSize] = item;
    ++currentSize;
}
template <typename T>
T& DynamicArray<T>::at(int index) {
    return data[index];
}
template <typename T>
const T& DynamicArray<T>::at(int index) const {
    return data[index];
}

template <typename T>
void DynamicArray<T>::removeAt(int index) {
    if (index < 0 || index >= currentSize) {
        return;
    }
    for (int i = index; i < currentSize - 1; ++i) {
        data[i] = data[i + 1];
    }
    --currentSize;
}

template <typename T>
int DynamicArray<T>::size() const {
    return currentSize;
}

template <typename T>
int DynamicArray<T>::capacity() const {
    return currentCapacity;
}
template <typename T>
void DynamicArray<T>::clear() {
    currentSize = 0;
}
template class DynamicArray<Clue>;
template class DynamicArray<Character*>;
template class DynamicArray<CulpritClueSet>;
template class DynamicArray<ScoreEntry>;


HeistException::HeistException(const string& msg, bool wrongWord)
    : message(msg), countsAsWrongWord(wrongWord) {}


HeistException::~HeistException() {}
string HeistException::getMessage() const {
    return message;
}

bool HeistException::isWrongWordPenalty() const {
    return countsAsWrongWord;
}


FileErrorException::FileErrorException(const string& msg)
    : HeistException("File Error: " + msg, false) {}

InvalidMenuChoiceException::InvalidMenuChoiceException(const string& msg)
    : HeistException("Invalid Menu Choice: " + msg, false) {}

InvalidLocationException::InvalidLocationException(const string& msg)
    : HeistException("Invalid Location: " + msg, false) {}

InvalidInterviewException::InvalidInterviewException(const string& msg)
    : HeistException("Invalid Interview: " + msg, false) {}

InvalidBoardPositionException::InvalidBoardPositionException(const string& msg)
    : HeistException("Invalid Board Position: " + msg, false) {}

DuplicateTileException::DuplicateTileException(const string& msg)
    : HeistException("Tile Placement Error: " + msg, false) {}

IncorrectWordException::IncorrectWordException(const string& msg)
    : HeistException("Incorrect Word: " + msg, true) {}

InvalidAccusationException::InvalidAccusationException(const string& msg)
    : HeistException("Invalid Accusation: " + msg, false) {}

EvidenceSource::EvidenceSource(const string& label) : sourceLabel(label) {}


EvidenceSource::~EvidenceSource() {}

string EvidenceSource::getSourceLabel() const {
    return sourceLabel;
}
RoomEvidencePath::RoomEvidencePath() : EvidenceSource("CaseEvidence"), roomClueCount(0) {}

RoomEvidencePath::~RoomEvidencePath() {}

void RoomEvidencePath::recordRoomClue() {
    ++roomClueCount;
}

int RoomEvidencePath::getRoomClueCount() const {
    return roomClueCount;
}

string RoomEvidencePath::describeEvidence() const {
    return "Room clues: " + to_string(roomClueCount);
}

InterviewEvidencePath::InterviewEvidencePath()
    : EvidenceSource("CaseEvidence"), interviewClueCount(0) {}

InterviewEvidencePath::~InterviewEvidencePath() {}

void InterviewEvidencePath::recordInterviewClue() {
    ++interviewClueCount;
}

int InterviewEvidencePath::getInterviewClueCount() const {
    return interviewClueCount;
}

string InterviewEvidencePath::describeEvidence() const {
    return "Interview clues: " + to_string(interviewClueCount);
}

CaseEvidenceTracker::CaseEvidenceTracker()
    : EvidenceSource("Study Room Locker Case"), RoomEvidencePath(), InterviewEvidencePath() {}

CaseEvidenceTracker::~CaseEvidenceTracker() {}

string CaseEvidenceTracker::describeEvidence() const {
    return "[" + sourceLabel + "] Location clues: " + to_string(roomClueCount)
           + ", Interview clues: " + to_string(interviewClueCount);
}

Character::Character(const string& charName, const string& charRole,
                     const string& charNat, int pos, bool culpritFlag,
                     const char letters[7])
    : name(charName), role(charRole), nationality(charNat),
      w2Pos(pos), isCulprit(culpritFlag), interviewed(false) {
    for (int i = 0; i < 7; ++i) {
        roleLetters[i] = letters[i];
    }
}

Character::~Character() {}

string Character::getName() const {
    return name;
}

string Character::getRole() const {
    return role;
}
string Character::getNationality() const {
    return nationality;
}

int Character::getW2Pos() const {
    return w2Pos;
}

bool Character::getIsCulprit() const {
    return isCulprit;
}

void Character::setIsCulprit(bool val) {
    isCulprit = val;
}
bool Character::isInterviewed() const {
    return interviewed;
}
void Character::setInterviewed(bool val) {
    interviewed = val;
}
char Character::getLetterForRole(const string& targetRole) const {
    int idx = mapRoleColumnIndex(targetRole);
    if (idx < 0 || idx >= 7) {
        return '?';
    }
    return roleLetters[idx];
}
VictimCharacter::VictimCharacter(const string& charName, const string& charRole,
                                 const string& charNat, int pos, bool culpritFlag,
                                 const char letters[7])
    : Character(charName, charRole, charNat, pos, culpritFlag, letters) {}

VictimCharacter::~VictimCharacter() {}
void VictimCharacter::giveStatement() const {
    cout << "  [" << name << " (" << role << ", " << nationality << ")]: "
              << "\"My locker behind the Study Room bookshelf was broken into during the party!\"\n";
}
string VictimCharacter::getRoleHint() const {
    return "Victim role: cannot be the culprit; focus accusation on one of the 7 suspects.";
}

SuspectCharacter::SuspectCharacter(const string& charName, const string& charRole,
                                   const string& charNat, int pos, bool culpritFlag,
                                   const char letters[7])
    : Character(charName, charRole, charNat, pos, culpritFlag, letters) {}

SuspectCharacter::~SuspectCharacter() {}
void SuspectCharacter::giveStatement() const {
    cout << "  [" << name << " (" << role << ", " << nationality << ")]: "
              << "\"I was near my assigned area when the locker in the Study Room was robbed.\"\n";
}
string SuspectCharacter::getRoleHint() const {
    return "Suspect role: " + role + " (Word 2 position: " + to_string(w2Pos) + ").";
}
HouseholdSuspect::HouseholdSuspect(const string& charName, const string& charRole,
                                   const string& charNat, int pos, bool culpritFlag,
                                   const char letters[7], const string& area)
    : SuspectCharacter(charName, charRole, charNat, pos, culpritFlag, letters), dutyArea(area) {}

HouseholdSuspect::~HouseholdSuspect() {}
string HouseholdSuspect::getDutyArea() const {
    return dutyArea;
}
void HouseholdSuspect::giveStatement() const {
    cout << "  [" << name << " (" << role << ", " << nationality << ") - Area: " << dutyArea << "]: "
              << "\"I stayed around " << dutyArea << " and did not open the Study Room locker.\"\n";
}
int Detective::letterIndex(char ch) const {
    char upper = toUpperAscii(ch);
    if (upper < 'A' || upper > 'Z') {
        return -1;
    }
    return static_cast<int>(upper - 'A');
}
Detective::Detective()
    : name("Detective"), credibility(100), turnsRemaining(25), collectedClues(16) {
    for (int i = 0; i < 26; ++i) {
        letterTracker[i].letter = static_cast<char>('A' + i);
        letterTracker[i].row1Collected = 0;
        letterTracker[i].row1Placed = 0;
        letterTracker[i].row2Collected = 0;
        letterTracker[i].row2Placed = 0;
    }
}
Detective::Detective(const string& detName, int startCredibility, int maxTurns)
    : name(detName), credibility(startCredibility), turnsRemaining(maxTurns), collectedClues(16) {
    for (int i = 0; i < 26; ++i) {
        letterTracker[i].letter = static_cast<char>('A' + i);
        letterTracker[i].row1Collected = 0;
        letterTracker[i].row1Placed = 0;
        letterTracker[i].row2Collected = 0;
        letterTracker[i].row2Placed = 0;
    }
}

Detective::Detective(const Detective& other)
    : name(other.name), credibility(other.credibility),
      turnsRemaining(other.turnsRemaining), collectedClues(other.collectedClues) {
    for (int i = 0; i < 26; ++i) {
        letterTracker[i] = other.letterTracker[i];
    }
}
Detective& Detective::operator=(const Detective& other) {
    if (this != &other) {
        name = other.name;
        credibility = other.credibility;
        turnsRemaining = other.turnsRemaining;
        collectedClues = other.collectedClues;
        for (int i = 0; i < 26; ++i) {
            letterTracker[i] = other.letterTracker[i];
        }
    }
    return *this;
}
Detective::~Detective() {}
string Detective::getName() const {
    return name;
}
void Detective::setName(const string& detName) {
    name = detName;
}
int Detective::getCredibility() const {
    return credibility;
}
int Detective::getTurnsRemaining() const {
    return turnsRemaining;
}
void Detective::consumeTurn(int count) {
    turnsRemaining -= count;
    if (turnsRemaining < 0) {
        turnsRemaining = 0;
    }
}
void Detective::addClue(const Clue& clue) {
    collectedClues.add(clue);
    int idx = letterIndex(clue.clueLetter);
    if (idx >= 0 && idx < 26) {
        if (clue.clueRow == WORD_ROW_1) {
            ++letterTracker[idx].row1Collected;
        } else {
            ++letterTracker[idx].row2Collected;
        }
    }
}
const DynamicArray<Clue>& Detective::getClues() const {
    return collectedClues;
}
bool Detective::hasUnusedLetterForRow(WordRow row, char letter) const {
    int idx = letterIndex(letter);
    if (idx < 0 || idx >= 26) {
        return false;
    }
    if (row == WORD_ROW_1) {
        return letterTracker[idx].row1Placed < letterTracker[idx].row1Collected;
    }
    return letterTracker[idx].row2Placed < letterTracker[idx].row2Collected;
}
bool Detective::matchesCollectedCluePosition(WordRow row, int position, char letter) const {
    char upper = toUpperAscii(letter);
    for (int i = 0; i < collectedClues.size(); ++i) {
        const Clue& c = collectedClues.at(i);
        if (c.clueRow == row && c.cluePosition == position && toUpperAscii(c.clueLetter) == upper) {
            return true;
        }
    }
    return false;
}
void Detective::markLetterUsed(WordRow row, char letter) {
    int idx = letterIndex(letter);
    if (idx < 0 || idx >= 26) {
        return;
    }
    if (row == WORD_ROW_1) {
        if (letterTracker[idx].row1Placed < letterTracker[idx].row1Collected) {
            ++letterTracker[idx].row1Placed;
        }
    } else {
        if (letterTracker[idx].row2Placed < letterTracker[idx].row2Collected) {
            ++letterTracker[idx].row2Placed;
        }
    }
}
void Detective::releaseLetter(WordRow row, char letter) {
    int idx = letterIndex(letter);
    if (idx < 0 || idx >= 26) {
        return;
    }
    if (row == WORD_ROW_1) {
        if (letterTracker[idx].row1Placed > 0) {
            --letterTracker[idx].row1Placed;
        }
    } else {
        if (letterTracker[idx].row2Placed > 0) {
            --letterTracker[idx].row2Placed;
        }
    }
}
void Detective::displayCollectedClues() const {
    cout << "  Collected Clues:\n";
    if (collectedClues.size() == 0) {
        cout << "    None yet. Visit locations (Word 1) or interview characters (Word 2).\n";
        return;
    }
    for (int i = 0; i < collectedClues.size(); ++i) {
        const Clue& c = collectedClues.at(i);
        int idx = letterIndex(c.clueLetter);
        int rem = 0;
        if (idx >= 0 && idx < 26) {
            rem = (c.clueRow == WORD_ROW_1)
                      ? (letterTracker[idx].row1Collected - letterTracker[idx].row1Placed)
                      : (letterTracker[idx].row2Collected - letterTracker[idx].row2Placed);
        }
        cout << "    - Word " << static_cast<int>(c.clueRow)
                  << ", Pos " << c.cluePosition
                  << ": '" << toUpperAscii(c.clueLetter) << "'"
                  << " (unused copies of letter in row: " << rem << ")\n";
    }
}
Detective& Detective::operator+=(int delta) {
    credibility += delta;
    if (credibility < 0) {
        credibility = 0;
    }
    if (credibility > 100) {
        credibility = 100;
    }
    return *this;
}

bool Detective::operator==(const Detective& other) const {
    return (name == other.name) && (credibility == other.credibility);
}
void printDetectiveSummary(const Detective& det) {
    
    cout << "\nDetective: " << det.name
              << " | Credibility: " << det.credibility
              << " | Turns Left: " << det.turnsRemaining
              << " | Clues Collected: " << det.collectedClues.size() << "\n";
}
void Cottage::freeLocations() {
    if (locations != nullptr) {
        for (int i = 0; i < locationCapacity; ++i) {
            delete locations[i];
            locations[i] = nullptr;
        }
        delete[] locations;
        locations = nullptr;
    }
    locationCount = 0;
    locationCapacity = 0;
}
Cottage::Cottage() : locations(nullptr), locationCount(0), locationCapacity(10) {
    locations = new Location*[locationCapacity];
    for (int i = 0; i < locationCapacity; ++i) {
        locations[i] = nullptr;
    }
}
Cottage::Cottage(const Cottage& other)
    : locations(nullptr), locationCount(0), locationCapacity(other.locationCapacity > 0 ? other.locationCapacity : 10) {
    locations = new Location*[locationCapacity];
    for (int i = 0; i < locationCapacity; ++i) {
        locations[i] = nullptr;
    }
    for (int i = 0; i < other.locationCount; ++i) {
        if (other.locations[i] != nullptr) {
            addLocation(*(other.locations[i]));
        }
    }
}
Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other) {
        freeLocations();
        locationCapacity = (other.locationCapacity > 0) ? other.locationCapacity : 10;
        locations = new Location*[locationCapacity];
        for (int i = 0; i < locationCapacity; ++i) {
            locations[i] = nullptr;
        }
        for (int i = 0; i < other.locationCount; ++i) {
            if (other.locations[i] != nullptr) {
                addLocation(*(other.locations[i]));
            }
        }
    }
    return *this;
}
Cottage::~Cottage() {
    freeLocations();
}
void Cottage::addLocation(const Location& loc) {
    if (locationCount >= locationCapacity) {
        return;
    }
    locations[locationCount] = new Location(loc);
    ++locationCount;
}
int Cottage::getLocationCount() const {
    return locationCount;
}
Location* Cottage::getLocation(int index) {
    if (index < 0 || index >= locationCount) {
        return nullptr;
    }
    return locations[index];
}
const Location* Cottage::getLocation(int index) const {
    if (index < 0 || index >= locationCount) {
        return nullptr;
    }
    return locations[index];
}
void Cottage::displayLocations() const {
    cout << "\n--- Cottage Locations ---\n";
    for (int i = 0; i < locationCount; ++i) {
        const Location* loc = locations[i];
        cout << "  " << (i + 1) << ". " << loc->locName
                  << " (W1 Pos: " << loc->boardPosLoc << ") - "
                  << (loc->locSearchFlag ? "[Searched]" : "[Unsearched]") << "\n";
    }
}
void ScrabbleBoard::allocateRows() {
    row1Tiles = new Tile[row1Length];
    row2Tiles = new Tile[row2Length];
    resetBoard();
}
void ScrabbleBoard::freeRows() {
    delete[] row1Tiles;
    row1Tiles = nullptr;
    delete[] row2Tiles;
    row2Tiles = nullptr;
}

ScrabbleBoard::ScrabbleBoard()
    : row1Tiles(nullptr), row1Length(7), row2Tiles(nullptr), row2Length(8) {
    allocateRows();
}
ScrabbleBoard::ScrabbleBoard(const ScrabbleBoard& other)
    : row1Tiles(nullptr), row1Length(other.row1Length),
      row2Tiles(nullptr), row2Length(other.row2Length) {
    row1Tiles = new Tile[row1Length];
    row2Tiles = new Tile[row2Length];
    for (int i = 0; i < row1Length; ++i) {
        row1Tiles[i] = other.row1Tiles[i];
    }
    for (int j = 0; j < row2Length; ++j) {
        row2Tiles[j] = other.row2Tiles[j];
    }
}
ScrabbleBoard& ScrabbleBoard::operator=(const ScrabbleBoard& other) {
    if (this != &other) {
        freeRows();
        row1Length = other.row1Length;
        row2Length = other.row2Length;
        row1Tiles = new Tile[row1Length];
        row2Tiles = new Tile[row2Length];
        for (int i = 0; i < row1Length; ++i) {
            row1Tiles[i] = other.row1Tiles[i];
        }
        for (int j = 0; j < row2Length; ++j) {
            row2Tiles[j] = other.row2Tiles[j];
        }
    }
    return *this;
}
ScrabbleBoard::~ScrabbleBoard() {
    freeRows();
}
void ScrabbleBoard::resetBoard() {
    for (int i = 0; i < row1Length; ++i) {
        row1Tiles[i].tileLetter = '_';
        row1Tiles[i].filled = false;
    }
    for (int j = 0; j < row2Length; ++j) {
        row2Tiles[j].tileLetter = '_';
        row2Tiles[j].filled = false;
    }
}
void ScrabbleBoard::placeLetter(WordRow row, int position, char letter) {
    if (row != WORD_ROW_1 && row != WORD_ROW_2) {
        throw InvalidBoardPositionException("Row must be 1 (Word 1) or 2 (Word 2).");
    }
    int maxPos = (row == WORD_ROW_1) ? row1Length : row2Length;
    if (position < 1 || position > maxPos) {
        throw InvalidBoardPositionException("Position must be between 1 and " + to_string(maxPos) + ".");
    }

    int idx = position - 1;
    Tile* targetArr = (row == WORD_ROW_1) ? row1Tiles : row2Tiles;
    if (targetArr[idx].filled) {
        throw DuplicateTileException("Position " + to_string(position) + " on Word " +
                                   to_string(static_cast<int>(row)) + " is already occupied.");
    }

    char upper = toUpperAscii(letter);
    if (upper < 'A' || upper > 'Z') {
        throw InvalidBoardPositionException("Only alphabetic letters A-Z can be placed on the board.");
    }

    targetArr[idx].tileLetter = upper;
    targetArr[idx].filled = true;
}
bool ScrabbleBoard::isTileFilled(WordRow row, int position) const {
    if (row != WORD_ROW_1 && row != WORD_ROW_2) {
        throw InvalidBoardPositionException("Row must be 1 or 2.");
    }
    int maxPos = (row == WORD_ROW_1) ? row1Length : row2Length;
    if (position < 1 || position > maxPos) {
        throw InvalidBoardPositionException("Position out of range.");
    }
    const Tile* targetArr = (row == WORD_ROW_1) ? row1Tiles : row2Tiles;
    return targetArr[position - 1].filled;
}
string ScrabbleBoard::extractWord(WordRow row) const {
    string word = "";
    if (row == WORD_ROW_1) {
        for (int i = 0; i < row1Length; ++i) {
            word += row1Tiles[i].tileLetter;
        }
    } else {
        for (int j = 0; j < row2Length; ++j) {
            word += row2Tiles[j].tileLetter;
        }
    }
    return word;
}
ostream& operator<<(ostream& os, const ScrabbleBoard& board) {
    os << "\n**************** SCRABBLE CLUE BOARD ***************\n";
    os << "Word 1 (7 letters - Cottage Locations):\n  Slot: ";
    for (int i = 0; i < board.row1Length; ++i) {
        os << " " << (i + 1) << "  ";
    }
    os << "\n  Tile: ";
    for (int i = 0; i < board.row1Length; ++i) {
        os << "[" << board.row1Tiles[i].tileLetter << "] ";
    }
    os << "\n\nWord 2 (8 letters - Character Interviews):\n  Slot: ";
    for (int j = 0; j < board.row2Length; ++j) {
        os << " " << (j + 1) << "  ";
    }
    os << "\n  Tile: ";
    for (int j = 0; j < board.row2Length; ++j) {
        os << "[" << board.row2Tiles[j].tileLetter << "] ";
    }
    os << "\n*****************************************\n";
    return os;
}

GameEngine* GameEngine::instance = nullptr;
GameEngine::GameEngine()
    : currentState(STATE_MENU), detective("Detective", 100, 25),
      cottage(), board(), evidenceTracker(), characters(10), clueSets(10),
      leaderboard(20), culpritRole(""), culpritName(""), targetWord1(""),
      targetWord2(""), wordsVerified(false), prngState(2654435761u) {
    rules.maxTurns = 25;
    rules.startingCredibility = 100;
    rules.wrongTurnPenalty = -5;
    rules.wrongWordPenalty = -10;
}
void GameEngine::clearCharacters() {
    for (int i = 0; i < characters.size(); ++i) {
        delete characters.at(i);
        characters.at(i) = nullptr;
    }
    characters.clear();
}
unsigned int GameEngine::nextPseudoRandom(const string& detName) {
    unsigned int mix = static_cast<unsigned int>(leaderboard.size()) * 2246822519u + 3266489917u;
    for (size_t i = 0; i < detName.size(); ++i) {
        mix = mix * 16777619u ^ static_cast<unsigned char>(detName[i]);
    }
    prngState = prngState ^ mix;
    prngState = 1664525u * prngState + 1013904223u;
    return prngState;
}
int GameEngine::roleToIndex(const string& roleName) const {
    return mapRoleColumnIndex(roleName);
}
void GameEngine::loadRules() {
    rules.maxTurns = 25;
    rules.startingCredibility = 100;
    rules.wrongTurnPenalty = -5;
    rules.wrongWordPenalty = -10;

    ifstream file("rules.txt");
    if (!file.is_open()) {
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        size_t eqPos = line.find('=');
        if (eqPos == string::npos) {
            continue;
        }
        string key = line.substr(0, eqPos);
        string valStr = line.substr(eqPos + 1);

        int parsedVal = 0;
        if (!tryParseInt(valStr, parsedVal)) {
            continue;
        }

        if (key == "Max_Turns" && parsedVal > 0) {
            rules.maxTurns = parsedVal;
        } else if (key == "Starting_Credibility" && parsedVal > 0) {
            rules.startingCredibility = parsedVal;
        } else if (key == "Every_Wrong_Turn") {
            rules.wrongTurnPenalty = (parsedVal < 0) ? parsedVal : -parsedVal;
        } else if (key == "Every_Wrong_Word") {
            rules.wrongWordPenalty = (parsedVal < 0) ? parsedVal : -parsedVal;
        }
    }
    file.close();
}
void GameEngine::loadCharacters() {
    clearCharacters();
    ifstream file("characters.txt");
    if (!file.is_open()) {
        throw FileErrorException("Cannot open characters.txt.");
    }

    string line;
    bool headerSeen = false;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        if (!headerSeen) {
            headerSeen = true;
            continue;
        }
    string fields[12];
        int fCount = 0;
        string token = "";
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '|') {
                if (fCount < 12) {
                    fields[fCount++] = token;
                }
                token = "";
            } else {
                token += line[i];
            }
        }
        if (fCount < 12) {
            fields[fCount++] = token;
        }
        if (fCount != 12 || fields[0].empty() || fields[1].empty() || fields[3].empty()) {
            throw FileErrorException("Malformed record in characters.txt.");
        }

        int w2Pos = 0;
        if (!tryParseInt(fields[3], w2Pos) || w2Pos < 1 || w2Pos > 8) {
            throw FileErrorException("Invalid W2Pos in characters.txt.");
        }

        char letters[7];
        for (int r = 0; r < 7; ++r) {
            if (fields[4 + r].empty()) {
                throw FileErrorException("Missing role letter in characters.txt.");
            }
            letters[r] = toUpperAscii(fields[4 + r][0]);
        }

        bool flag = (fields[11] == "1");
        Character* person = nullptr;
        if (fields[1] == "Victim") {
            person = new VictimCharacter(fields[0], fields[1], fields[2], w2Pos, flag, letters);
        } else if (fields[1] == "Cook" || fields[1] == "Guard" || fields[1] == "Servant") {
            person = new HouseholdSuspect(fields[0], fields[1], fields[2], w2Pos, flag, letters, fields[1] + " Post");
        } else {
            person = new SuspectCharacter(fields[0], fields[1], fields[2], w2Pos, flag, letters);
        }
        characters.add(person);
    }
    file.close();

    if (characters.size() != 8) {
        throw FileErrorException("characters.txt must contain exactly 8 character rows.");
    }
}
void GameEngine::loadLocations() {
    cottage = Cottage();
    ifstream file("locations.txt");
    if (!file.is_open()) {
        throw FileErrorException("Cannot open locations.txt.");
    }

  string line;
    bool headerSeen = false;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        if (!headerSeen) {
            headerSeen = true;
            continue;
        }
string fields[9];
        int fCount = 0;
        string token = "";
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '|') {
                if (fCount < 9) {
                    fields[fCount++] = token;
                }
                token = "";
            } else {
                token += line[i];
            }
        }
        if (fCount < 9) {
            fields[fCount++] = token;
        }
        if (fCount != 9 || fields[0].empty() || fields[1].empty()) {
            throw FileErrorException("Malformed record in locations.txt.");
        }

        int pos = 0;
        if (!tryParseInt(fields[1], pos) || pos < 1 || pos > 7) {
            throw FileErrorException("Invalid W1Pos in locations.txt.");
        }

        Location loc;
        loc.locName = fields[0];
        loc.boardPosLoc = pos;
        loc.locRow = WORD_ROW_1;
        loc.locSearchFlag = false;
        for (int r = 0; r < 7; ++r) {
            if (fields[2 + r].empty()) {
                throw FileErrorException("Missing role letter in locations.txt.");
            }
            loc.roleLetters[r] = toUpperAscii(fields[2 + r][0]);
        }
        loc.letterClueLoc = loc.roleLetters[0];
        cottage.addLocation(loc);
    }
    file.close();

    if (cottage.getLocationCount() != 7) {
        throw FileErrorException("locations.txt must contain exactly 7 cottage locations.");
    }
}
void GameEngine::loadClueSets() {
    clueSets.clear();
    ifstream file("clue.txt");
    if (!file.is_open()) {
        throw FileErrorException("Cannot open clue.txt.");
    }
   string line;
    bool headerSeen = false;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        if (!headerSeen) {
            headerSeen = true;
            continue;
        }

        size_t p1 = line.find('|');
        size_t p2 = (p1 == string::npos) ? string::npos : line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) {
            throw FileErrorException("Malformed row in clue.txt.");
        }

        CulpritClueSet set;
        set.culpritRole = line.substr(0, p1);
        set.word1 = line.substr(p1 + 1, p2 - p1 - 1);
        set.word2 = line.substr(p2 + 1);
        if (set.culpritRole.empty() || set.word1.empty() || set.word2.empty()) {
            throw FileErrorException("Empty field in clue.txt.");
        }
        clueSets.add(set);
    }
    file.close();

    if (clueSets.size() != 7) {
        throw FileErrorException("clue.txt must contain 7 suspect clue word sets.");
    }
}
void GameEngine::loadLeaderboard() {
    leaderboard.clear();
    ifstream file("leader/scoreBoard.txt");
    if (!file.is_open()) {
        return;
    }

    string line;
    bool headerSeen = false;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        if (!headerSeen) {
            headerSeen = true;
            continue;
        }

       string fields[6];
        int fCount = 0;
        string token = "";
        for (size_t i = 0; i < line.size(); ++i) {
            if (line[i] == '|') {
                if (fCount < 6) {
                    fields[fCount++] = token;
                }
                token = "";
            } else {
                token += line[i];
            }
        }
        if (fCount < 6) {
            fields[fCount++] = token;
        }
        if (fCount != 6) {
            continue;
        }

        int cred = 0;
        int turns = 0;
        if (!tryParseInt(fields[2], cred) || !tryParseInt(fields[3], turns)) {
            continue;
        }

        ScoreEntry entry;
        entry.detectiveName = fields[0];
        entry.result = fields[1];
        entry.credibility = cred;
        entry.turnsLeft = turns;
        entry.culprit = fields[4];
        entry.date = fields[5];
        leaderboard.add(entry);
    }
    file.close();
}
bool GameEngine::saveLeaderboardEntry(const string& resultStr) const {
   string enteredDate = "";
    while (true) {
       cout << "\nEnter date for scoreboard (e.g., DD-MM-YY, no spaces or '|'): ";
        getline(cin, enteredDate);
        if (isValidDateInput(enteredDate)) {
            break;
        }
       cout << "Invalid date input. Enter a non-empty date without spaces or '|'.\n";
    }

    ScoreEntry entry;
    entry.detectiveName = detective.getName();
    entry.result = resultStr;
    entry.credibility = detective.getCredibility();
    entry.turnsLeft = detective.getTurnsRemaining();
    entry.culprit = culpritRole;
    entry.date = enteredDate;

    ofstream outFile("leader/scoreBoard.txt", ios::app);
    if (!outFile.is_open()) {
        cout << "\n[Warning] Could not save to leader/scoreBoard.txt. "
                  << "Make sure the 'leader' folder exists in the working directory.\n";
        return false;
    }

    outFile << entry.detectiveName << "|"
            << entry.result << "|"
            << entry.credibility << "|";
    if (entry.turnsLeft < 10) {
        outFile << "0";
    }
    outFile << entry.turnsLeft << "|"
            << entry.culprit << "|"
            << entry.date << "\n";
    outFile.close();
    cout << "Score recorded in leader/scoreBoard.txt.\n";
    return true;
}

void GameEngine::selectCulpritAndWords(const string& detName) {
    int suspectIdxList[8];
    int suspectCount = 0;

    for (int i = 0; i < characters.size(); ++i) {
        characters.at(i)->setIsCulprit(false);
        characters.at(i)->setInterviewed(false);
        if (characters.at(i)->getRole() != "Victim") {
            suspectIdxList[suspectCount++] = i;
        }
    }

    if (suspectCount != 7) {
        throw FileErrorException("Expected exactly 7 suspects (excluding Victim).");
    }

    unsigned int rnd = nextPseudoRandom(detName);
    int selectedIdx = suspectIdxList[rnd % static_cast<unsigned int>(suspectCount)];
    Character* culprit = characters.at(selectedIdx);
    culprit->setIsCulprit(true);

    culpritRole = culprit->getRole();
    culpritName = culprit->getName();
    targetWord1 = "";
    targetWord2 = "";

    for (int i = 0; i < clueSets.size(); ++i) {
        if (clueSets.at(i).culpritRole == culpritRole) {
            targetWord1 = clueSets.at(i).word1;
            targetWord2 = clueSets.at(i).word2;
            break;
        }
    }

    if (targetWord1.empty() || targetWord2.empty()) {
        throw FileErrorException("Missing clue words for selected culprit role: " + culpritRole);
    }

    int roleCol = roleToIndex(culpritRole);
    if (roleCol >= 0 && roleCol < 7) {
        for (int i = 0; i < cottage.getLocationCount(); ++i) {
            Location* loc = cottage.getLocation(i);
            if (loc != nullptr) {
                loc->letterClueLoc = loc->roleLetters[roleCol];
            }
        }
    }
}
void GameEngine::displayMainMenu() const {
    cout << "\n***************************************\n";
    cout << "          THE LOCKER HEIST\n";
    cout << "******************************************\n";
    cout << "  1. New Game\n";
    cout << "  2. Leader/Score Board\n";
    cout << "  3. About\n";
    cout << "  4. Rules\n";
    cout << "  5. Exit\n";
    cout << "Enter choice (1-5): ";
}

void GameEngine::displayAbout() const {
    ifstream file("about.txt");
    if (!file.is_open()) {
        throw FileErrorException("Cannot open about.txt.");
    }
    cout << "\n";
   string line;
    while (getline(file, line)) {
        cout << line << "\n";
    }
    file.close();
}
void GameEngine::displayRules() const {
    cout << "\n--- GAME RULES ---\n";
    cout << "  Max Turns:            " << rules.maxTurns << "\n";
    cout << "  Starting Credibility: " << rules.startingCredibility << "\n";
    cout << "  Wrong Action Penalty: " << rules.wrongTurnPenalty << " credibility\n";
    cout << "  Wrong Word Penalty:   " << rules.wrongWordPenalty << " credibility\n";
    cout << "  View Scrabble Board:  0 turns\n";
    cout << "  Win Condition:        Verify both words, then accuse the correct culprit\n";
    cout << "  Lose Condition:       Credibility reaches 0 or turns run out\n";
}
void GameEngine::displayLeaderboard() const {
    ifstream file("leader/scoreBoard.txt");
    if (!file.is_open()) {
        cout << "\nScore board file 'leader/scoreBoard.txt' could not be opened.\n";
        cout << "Ensure the 'leader' folder exists and contains scoreBoard.txt.\n";
        return;
    }
    cout << "\n******************** SCORE BOARD ************************\n";
    string line;
    bool hasLine = false;
    while (getline(file, line)) {
        if (!line.empty()) {
            cout << "  " << line << "\n";
            hasLine = true;
        }
    }
    if (!hasLine) {
        cout << "  (No records found)\n";
    }
    file.close();
}
void GameEngine::runNewGame() {
    loadRules();
    loadCharacters();
    loadLocations();
    loadClueSets();
    board.resetBoard();
    evidenceTracker = CaseEvidenceTracker();
    wordsVerified = false;

    string detName = "";
    while (true) {
       cout << "\nEnter detective name (no spaces; use '_' or '.'): ";
       getline(cin, detName);
        if (isValidDetectiveName(detName)) {
            break;
        }
        cout << "Invalid name. Do not leave blank or use spaces; use '_' or '.' instead.\n";
    }

    detective = Detective(detName, rules.startingCredibility, rules.maxTurns);
    selectCulpritAndWords(detName);
    currentState = STATE_PLAYING;

    cout << "\nInvestigation started for " << detective.getName() << ".\n";
    cout << "Visit the 7 locations for Word 1 clues and interview the 8 people for Word 2 clues.\n";
    investigationLoop();
}
void GameEngine::investigationLoop() {
    while (currentState == STATE_PLAYING) {
        if (detective.getCredibility() <= 0 || detective.getTurnsRemaining() <= 0) {
            currentState = STATE_LOST;
            saveLeaderboardEntry("LOSE");
            displayFinalOutcome(false);
            currentState = STATE_MENU;
            return;
        }

        printDetectiveSummary(detective);
        cout << "  " << evidenceTracker.describeEvidence()
                  << " | Words Verified: " << (wordsVerified ? "Yes" : "No") << "\n";
        detective.displayCollectedClues();

        cout << "\n***** Investigation Menu *****\n";
        cout << "  1. Visit Cottage Location (1 turn)\n";
        cout << "  2. Interview Character (1 turn)\n";
        cout << "  3. Place Collected Letter on Scrabble Board (1 turn)\n";
        cout << "  4. View Scrabble Board (0 turns)\n";
        cout << "  5. Verify Formed Words (1 turn)\n";
        cout << "  6. Accuse Culprit (1 turn)\n";
        cout << "  7. Return to Main Menu\n";
        cout << "Enter choice (1-7): ";

        int choice = 0;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
           cout << "Please enter a valid integer (1-7).\n";
            continue;
        }
        cin.ignore(10000, '\n');

        try {
            if (choice < 1 || choice > 7) {
                throw InvalidMenuChoiceException("Investigation menu option must be between 1 and 7.");
            }

            if (choice == 1) {
                handleVisitLocation();
            } else if (choice == 2) {
                handleInterviewCharacter();
            } else if (choice == 3) {
                handlePlaceTile();
            } else if (choice == 4) {
               cout << board;
            } else if (choice == 5) {
                handleVerifyWords();
            } else if (choice == 6) {
                handleAccusation();
            } else if (choice == 7) {
                currentState = STATE_MENU;
                return;
            }
        } catch (const HeistException& ex) {
            cout << "\n[!] " << ex.getMessage() << "\n";
            if (ex.isWrongWordPenalty()) {
                detective += rules.wrongWordPenalty;
                cout << "Applied wrong-word penalty: " << rules.wrongWordPenalty << " credibility.\n";
            } else {
                detective += rules.wrongTurnPenalty;
                cout << "Applied wrong-action penalty: " << rules.wrongTurnPenalty << " credibility.\n";
            }
        }

        if (currentState == STATE_PLAYING &&
            (detective.getCredibility() <= 0 || detective.getTurnsRemaining() <= 0)) {
            currentState = STATE_LOST;
            saveLeaderboardEntry("LOSE");
            displayFinalOutcome(false);
            currentState = STATE_MENU;
            return;
        }
    }
}
void GameEngine::handleVisitLocation() {
    cottage.displayLocations();
    cout << "Select location (1-" << cottage.getLocationCount() << "): ";
    int locNum = 0;
    if (!(cin >> locNum)) {
        cin.clear();
        cin.ignore(10000, '\n');
        detective.consumeTurn(1);
        throw InvalidLocationException("Location choice must be numeric.");
    }
    cin.ignore(10000, '\n');

    detective.consumeTurn(1);

    if (locNum < 1 || locNum > cottage.getLocationCount()) {
        throw InvalidLocationException("Location selection out of range.");
    }

    Location* loc = cottage.getLocation(locNum - 1);
    if (loc->locSearchFlag) {
        throw InvalidLocationException(loc->locName + " has already been searched.");
    }

    loc->locSearchFlag = true;
    evidenceTracker.recordRoomClue();

    Clue clue;
    clue.clueLetter = loc->letterClueLoc;
    clue.cluePosition = loc->boardPosLoc;
    clue.clueRow = WORD_ROW_1;
    detective.addClue(clue);

    cout << "\nSearched " << loc->locName << ": collected letter '" << clue.clueLetter
              << "' (Word 1, position " << clue.cluePosition << ").\n";
}
void GameEngine::handleInterviewCharacter() {
    cout << "\n--- Cottage Occupants ---\n";
    for (int i = 0; i < characters.size(); ++i) {
        const Character* person = characters.at(i);
        cout << "  " << (i + 1) << ". " << person->getName()
                  << " (" << person->getRole() << ") "
                  << (person->isInterviewed() ? "[Interviewed]" : "[Not Interviewed]") << "\n";
    }

    cout << "Select person to interview (1-" << characters.size() << "): ";
    int charNum = 0;
    if (!(cin >> charNum)) {
        cin.clear();
        cin.ignore(10000, '\n');
        detective.consumeTurn(1);
        throw InvalidInterviewException("Character selection must be numeric.");
    }
    cin.ignore(10000, '\n');

    detective.consumeTurn(1);

    if (charNum < 1 || charNum > characters.size()) {
        throw InvalidInterviewException("Character selection out of range.");
    }

    Character* person = characters.at(charNum - 1);
    if (person->isInterviewed()) {
        throw InvalidInterviewException(person->getName() + " has already been interviewed.");
    }

    person->setInterviewed(true);
    evidenceTracker.recordInterviewClue();
    person->giveStatement();

    char letter = person->getLetterForRole(culpritRole);
    Clue clue;
    clue.clueLetter = letter;
    clue.cluePosition = person->getW2Pos();
    clue.clueRow = WORD_ROW_2;
    detective.addClue(clue);

    cout << "  Interview clue: letter '" << letter << "' (Word 2, position "
              << person->getW2Pos() << ").\n";
}

void GameEngine::handlePlaceTile() {
    cout << board;
    detective.displayCollectedClues();

    cout << "Enter row (1 for Word 1 [locations], 2 for Word 2 [interviews]): ";
    int rowNum = 0;
    if (!(cin >> rowNum)) {
        cin.clear();
        cin.ignore(10000, '\n');
        detective.consumeTurn(1);
        throw InvalidBoardPositionException("Row input must be 1 or 2.");
    }

    cout << "Enter slot position: ";
    int pos = 0;
    if (!(cin >> pos)) {
        cin.clear();
        cin.ignore(10000, '\n');
        detective.consumeTurn(1);
        throw InvalidBoardPositionException("Position input must be an integer.");
    }

   cout << "Enter collected letter (A-Z): ";
    char ch = '?';
    cin >> ch;
    cin.ignore(10000, '\n');

    detective.consumeTurn(1);

    if (rowNum != 1 && rowNum != 2) {
        throw InvalidBoardPositionException("Row must be 1 or 2.");
    }
    WordRow targetRow = (rowNum == 1) ? WORD_ROW_1 : WORD_ROW_2;

    int maxPos = (targetRow == WORD_ROW_1) ? 7 : 8;
    if (pos < 1 || pos > maxPos) {
        throw InvalidBoardPositionException("Position must be between 1 and " + to_string(maxPos) + ".");
    }

    char upper = toUpperAscii(ch);
    if (upper < 'A' || upper > 'Z') {
        throw InvalidBoardPositionException("Letter must be between A and Z.");
    }

    if (!detective.hasUnusedLetterForRow(targetRow, upper)) {
        throw DuplicateTileException("No unused collected '" + string(1, upper) +
                                   "' available for Word " + to_string(rowNum) + ".");
    }

    if (!detective.matchesCollectedCluePosition(targetRow, pos, upper)) {
        throw InvalidBoardPositionException("Letter '" + string(1, upper) +
                                           "' was not collected for Word " + to_string(rowNum) +
                                           " at position " + to_string(pos) + ".");
    }

    detective.markLetterUsed(targetRow, upper);
    try {
        board.placeLetter(targetRow, pos, upper);
    } catch (...) {
        detective.releaseLetter(targetRow, upper);
        throw;
    }

    wordsVerified = false;
cout << "Placed '" << upper << "' on Word " << rowNum << " at position " << pos << ".\n";
}

void GameEngine::handleVerifyWords() {
    detective.consumeTurn(1);
    string formed1 = board.extractWord(WORD_ROW_1);
    string formed2 = board.extractWord(WORD_ROW_2);

    cout << "\nVerifying board words:\n";
    cout << "  Word 1: " << formed1 << "\n";
   cout << "  Word 2: " << formed2 << "\n";

    if (formed1 == targetWord1 && formed2 == targetWord2) {
        wordsVerified = true;
       cout << "Both words verified! You may now accuse a suspect.\n";
    } else {
        wordsVerified = false;
        throw IncorrectWordException("Formed words do not match the culprit's clue words.");
    }
}
void GameEngine::handleAccusation() {
    if (!wordsVerified) {
        detective.consumeTurn(1);
        throw InvalidAccusationException("You must verify both formed words (Option 5) before making an accusation.");
    }

    cout << "\n--- Suspects (7) ---\n";
    int suspectIndices[8];
    int count = 0;
    for (int i = 0; i < characters.size(); ++i) {
        if (characters.at(i)->getRole() != "Victim") {
            suspectIndices[count] = i;
            cout << "  " << (count + 1) << ". " << characters.at(i)->getName()
                      << " (" << characters.at(i)->getRole() << ")\n";
            ++count;
        }
    }
    cout << "Choose suspect to accuse (1-" << count << "): ";
    int accNum = 0;
    if (!(cin >> accNum)) {
       cin.clear();
        cin.ignore(10000, '\n');
        detective.consumeTurn(1);
        throw InvalidAccusationException("Accusation choice must be numeric.");
    }
    cin.ignore(10000, '\n');

    detective.consumeTurn(1);

    if (accNum < 1 || accNum > count) {
        throw InvalidAccusationException("Accusation choice out of range.");
    }

    Character* accused = characters.at(suspectIndices[accNum - 1]);

    if (accused->getIsCulprit()) {
        currentState = STATE_WON;
        saveLeaderboardEntry("WIN");
        displayFinalOutcome(true);
        currentState = STATE_MENU;
    } else {
        cout << "\n" << accused->getName() << " is not the culprit.\n";
        throw InvalidAccusationException("Incorrect accusation against " + accused->getName() + ".");
    }
}
void GameEngine::displayFinalOutcome(bool won) const {
    cout << "\n********************************************\n";
    if (won) {
        cout << "               YOU WIN - CASE SOLVED\n";
    } else {
        cout << "               YOU LOSE - CASE FAILED\n";
    }
    cout << "***********************************************\n";
    cout << "  Detective:     " << detective.getName() << "\n";
    cout << "  Culprit:       " << culpritName << " (" << culpritRole << ")\n";
    cout << "  Target Word 1: " << targetWord1 << "\n";
    cout << "  Target Word 2: " << targetWord2 << "\n";
    cout << "  Credibility:   " << detective.getCredibility() << "\n";
    cout << "  Turns Left:    " << detective.getTurnsRemaining() << "\n";
    cout << "**************************************************\n";
}

GameEngine::~GameEngine() {
    clearCharacters();
}
GameEngine& GameEngine::getInstance() {
    if (instance == nullptr) {
        instance = new GameEngine();
    }
    return *instance;
}
void GameEngine::run() {
    loadRules();
    loadLeaderboard();
    currentState = STATE_MENU;

    while (currentState != STATE_EXIT) {
        displayMainMenu();
        int rawChoice = 0;
        if (!(cin >> rawChoice)){
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a number from 1 to 5.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        try {
            if (rawChoice < MENU_NEW_GAME || rawChoice > MENU_EXIT) {
                throw InvalidMenuChoiceException("Main menu choice must be between 1 and 5.");
            }

            MenuChoice choice = static_cast<MenuChoice>(rawChoice);
            if (choice == MENU_NEW_GAME) {
                runNewGame();
            } else if (choice == MENU_LEADERBOARD) {
                displayLeaderboard();
            } else if (choice == MENU_ABOUT) {
                displayAbout();
            } else if (choice == MENU_RULES) {
                displayRules();
            } else if (choice == MENU_EXIT) {
                currentState = STATE_EXIT;
                cout << "\nExiting The Locker Heist.\n";
            }
        } catch (const HeistException& ex) {
            cout << "\n[!] " << ex.getMessage() << "\n";
        }
    }

    delete instance;
    instance = nullptr;
}

bool tryParseInt(const string& text, int& outValue) {
    if (text.empty()) {
        return false;
    }

    size_t idx = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        idx = 1;
    } else if (text[0] == '+') {
        idx = 1;
    }

    if (idx >= text.size()) {
        return false;
    }

    long long acc = 0;
    for (; idx < text.size(); ++idx) {
        char ch = text[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + static_cast<long long>(ch - '0');
        if (!negative && acc > 2147483647LL) {
            return false;
        }
        if (negative && acc > 2147483648LL) {
            return false;
        }
    }

    outValue = negative ? static_cast<int>(-acc) : static_cast<int>(acc);
    return true;
}
bool isValidDetectiveName(const string& candidate) {
    if (candidate.empty()) {
        return false;
    }
    for (size_t i = 0; i < candidate.size(); ++i) {
        char c = candidate[i];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            return false;
        }
    }
    return true;
}

bool isValidDateInput(const string& dateStr) {
    if (dateStr.empty()) {
        return false;
    }
    for (size_t i = 0; i < dateStr.size(); ++i) {
        char c = dateStr[i];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '|') {
            return false;
        }
    }
    return true;
}

int mapRoleColumnIndex(const string& roleLabel) {
    if (roleLabel == "Cook") return 0;
    if (roleLabel == "Guard") return 1;
    if (roleLabel == "Servant") return 2;
    if (roleLabel == "Partner 1") return 3;
    if (roleLabel == "Partner 2") return 4;
    if (roleLabel == "PA") return 5;
    if (roleLabel == "Child") return 6;
    return -1;
}

char toUpperAscii(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return static_cast<char>(ch - 'a' + 'A');
    }
    return ch;
}