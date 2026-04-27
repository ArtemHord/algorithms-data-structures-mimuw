#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <set>
#include <unordered_map>
using namespace std;

struct Event{
    int position;
    int time;
    bool isEnd;
    int eventId;
    Event() : position(0), time(0), isEnd(false), eventId(-1) {}
    Event(int pos, int time, bool end, int id) : position(pos), time(time), isEnd(end), eventId(id) {}
};

bool sortEventsByPosition(const Event& a, const Event& b) {
    if (a.position != b.position) {
        return a.position < b.position;
    }
    if (a.isEnd != b.isEnd) {
        return !a.isEnd;
    }
    return a.eventId < b.eventId;
}

vector<long> initializeSegmentTree(int size, int* base) {
    *base = pow(2, ceil(log2(size)));
    return vector<long>(2 * *base, 0);
}

void updateSegmentTree(vector<long>& tree, int base, int index, bool increment) {
    index += base;
    tree[index] += increment ? 1 : -1;
    for (index /= 2; index > 0; index /= 2) {
        tree[index] += increment ? 1 : -1;
    }
}

long queryTree(vector<long>& tree, int base, int left, int right) {
    long sum = 0;
    left = left - 1 + base;
    right = right + 1 + base;
    while (left / 2 != right / 2) {
        if (left % 2 == 0) sum += tree[left + 1];
        if (right % 2 == 1) sum += tree[right - 1];
        left /= 2; right /= 2;
    }
    return sum;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<Event> events;
    events.reserve(2 * n);
    set<int> uniqueTimes;

    for (int i = 0; i < n; i++) {
        int start, end, time;
        cin >> start >> end >> time;
        events.emplace_back(start, time, false, i);
        events.emplace_back(end, time, true, i);
        uniqueTimes.insert(time);
    }

    vector<int> sortedTimes(uniqueTimes.begin(), uniqueTimes.end());
    int timesCount = sortedTimes.size();

    vector<int> minTime(timesCount, -1), maxTime(timesCount, -1);
    for (int i = 0; i < timesCount; i++) {
        int t = sortedTimes[i];
        minTime[i] = *uniqueTimes.lower_bound(t - k);
        auto it = uniqueTimes.lower_bound(t + k);
        if (it == uniqueTimes.end() || *it - t > k) it--;
        maxTime[i] = *it;
    }

    unordered_map<int, int> timeMapping;
    for (int i = 0; i < timesCount; i++) {
        timeMapping[sortedTimes[i]] = i;
    }

    sort(events.begin(), events.end(), sortEventsByPosition);

    int base;
    vector<long> segTree = initializeSegmentTree(timesCount, &base);

    long int totalEvents = 0;
    for (const auto& event : events) {
        int currentTime = timeMapping[event.time];
        if (!event.isEnd) {
            updateSegmentTree(segTree, base, currentTime, true);
        } else {
            int left = timeMapping[minTime[currentTime]];
            int right = timeMapping[maxTime[currentTime]];
            updateSegmentTree(segTree, base, currentTime, false);
            totalEvents += queryTree(segTree, base, left, right);
        }
    }
    cout << totalEvents;
    return 0;
}