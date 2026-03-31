#include "SearchSort.h"
#include <algorithm>

void SearchSort::Merge(std::vector<Quest>& quests, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<Quest> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = quests[left + i];
    for (int j = 0; j < n2; j++) R[j] = quests[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].dateAdded <= R[j].dateAdded) {
            quests[k] = L[i];
            i++;
        } else {
            quests[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        quests[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        quests[k] = R[j];
        j++;
        k++;
    }
}

void SearchSort::MergeSortQuestsByDate(std::vector<Quest>& quests, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    MergeSortQuestsByDate(quests, left, mid);
    MergeSortQuestsByDate(quests, mid + 1, right);
    Merge(quests, left, mid, right);
}

int SearchSort::Partition(std::vector<Quest>& quests, int low, int high) {
    int pivot = quests[high].rewardXp;
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (quests[j].rewardXp > pivot) { // Descending
            i++;
            std::swap(quests[i], quests[j]);
        }
    }
    std::swap(quests[i + 1], quests[high]);
    return (i + 1);
}

void SearchSort::QuickSortQuestsByReward(std::vector<Quest>& quests, int low, int high) {
    if (low < high) {
        int pi = Partition(quests, low, high);
        QuickSortQuestsByReward(quests, low, pi - 1);
        QuickSortQuestsByReward(quests, pi + 1, high);
    }
}

int SearchSort::BinarySearchQuestById(const std::vector<Quest>& quests, int id) {
    // Requires quests sorted by ID. Assuming they are or we just do binary search assuming ID is sequential
    int left = 0;
    int right = quests.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (quests[mid].id == id) return mid;
        if (quests[mid].id < id) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

std::vector<Quest> SearchSort::SearchQuestsByTitle(const std::vector<Quest>& quests, std::string keyword) {
    std::vector<Quest> res;
    // convert keyword to lower
    std::string lowerKeyword = keyword;
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);

    for(const auto& q : quests) {
        std::string lowerTitle = q.title;
        std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
        if (lowerTitle.find(lowerKeyword) != std::string::npos) {
            res.push_back(q);
        }
    }
    return res;
}
