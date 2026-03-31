#ifndef SEARCHSORT_H
#define SEARCHSORT_H

#include <vector>
#include <string>
#include "../models/Quest.h"

class SearchSort {
public:
    static void MergeSortQuestsByDate(std::vector<Quest>& quests, int left, int right);
    static void QuickSortQuestsByReward(std::vector<Quest>& quests, int low, int high);
    
    // Binary search expects sorted by attribute
    static int BinarySearchQuestById(const std::vector<Quest>& quests, int id);
    
    // Linear search for substring match
    static std::vector<Quest> SearchQuestsByTitle(const std::vector<Quest>& quests, std::string keyword);

private:
    static void Merge(std::vector<Quest>& quests, int left, int mid, int right);
    static int Partition(std::vector<Quest>& quests, int low, int high);
};

#endif
