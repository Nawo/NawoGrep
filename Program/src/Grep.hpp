#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <queue>
#include <regex>
#include <stack>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "FindedFiles.hpp"

class Grep {
private:
    // START PROGRAM VARIABLES
    int searchedFiles = 0;
    std::atomic<int> filesWithPattern{0};  // updated from worker threads
    std::atomic<int> patternsNumber{0};
    int numberOfThreads = 4;

    std::string pattern;
    std::string startSearchDirection = ".";
    std::string logFile = "NawoGrep";
    std::string resultFile = "NawoGrep";

    // PARSE FILES VARIABLES
    int lineNumber = 1;
    int inFilePatternsNumber = 0;
    bool find = false;

    // CONTAINERS
    std::array<char, 6> chars{',', '.', ' ', ':', '!', '?'};

    std::deque<std::filesystem::directory_entry> filesToParse;
    std::deque<std::shared_ptr<FindedFiles>> parsedFilesWithPattern;

    std::vector<std::thread> threads;

    std::multimap<std::thread::id, std::string> toLogFile;
    std::map<std::thread::id, int> threadFileCount;
    std::vector<std::pair<std::thread::id, int>> sortedThreads;

    // MUTEX

    std::mutex queueMutex;
    std::mutex findedFilesMutex;

    // TIME VARIABLES
    std::chrono::steady_clock::time_point startProgramTime;
    std::chrono::steady_clock::time_point endProgramTime;

    // FUNCTIONS
    void parseArguments(const int& argc, char* argv[]);
    void getStartTime();
    void searchFiles();
    void processFilesInQueue();
    void parseFiles();
    void saveToResultFile();
    void saveToLogFile();
    void getEndTime();
    void printVariables();

public:
    Grep() = default;
    Grep(const int& argc, char* argv[]);

    ~Grep() = default;

    void run();
    int countPatternInLine(const std::string lineInFile, const std::string& pattern);
};