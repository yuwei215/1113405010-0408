#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

struct DataPoint {
    vector<int> features;
    int label; // 1 = 已逃出城市, 0 = 未逃出城市
};

// 計算簡單差距
int difference(vector<int>& a, vector<int>& b) {
    int sum = 0;
    int i;
    for (i = 0; i < a.size(); i++) {
        sum += abs(a[i] - b[i]);
    }
    return sum;
}

int knnClassify(vector<DataPoint>& dataset, vector<int>& testPoint, int k) {
    vector< pair<int, int> > diffList;
    int i;

    for (i = 0; i < dataset.size(); i++) {
        int diff = difference(dataset[i].features, testPoint);

        // 若完全一樣，視為自己，跳過
        if (diff == 0) {
            continue;
        }

        diffList.push_back(make_pair(diff, dataset[i].label));
    }

    sort(diffList.begin(), diffList.end());

    if (k > diffList.size()) {
        k = diffList.size();
    }

    int escaped = 0;
    int notEscaped = 0;

    cout << "\n前 " << k << " 個最相似的人（不包含自己）：" << endl;
    for (i = 0; i < k; i++) {
        cout << "差距: " << diffList[i].first
             << " , 類別: " << diffList[i].second;

        if (diffList[i].second == 1)
            cout << "（已逃出城市）";
        else
            cout << "（未逃出城市）";

        cout << endl;

        if (diffList[i].second == 1)
            escaped++;
        else
            notEscaped++;
    }

    if (escaped > notEscaped)
        return 1;
    else
        return 0;
}

int main() {
    vector<DataPoint> dataset;

    DataPoint p1;
    p1.features.push_back(8);
    p1.features.push_back(3);
    p1.features.push_back(4);
    p1.label = 1;
    dataset.push_back(p1);

    DataPoint p2;
    p2.features.push_back(7);
    p2.features.push_back(2);
    p2.features.push_back(5);
    p2.label = 1;
    dataset.push_back(p2);

    DataPoint p3;
    p3.features.push_back(9);
    p3.features.push_back(4);
    p3.features.push_back(3);
    p3.label = 1;
    dataset.push_back(p3);

    DataPoint p4;
    p4.features.push_back(3);
    p4.features.push_back(8);
    p4.features.push_back(9);
    p4.label = 0;
    dataset.push_back(p4);

    DataPoint p5;
    p5.features.push_back(2);
    p5.features.push_back(9);
    p5.features.push_back(8);
    p5.label = 0;
    dataset.push_back(p5);

    DataPoint p6;
    p6.features.push_back(4);
    p6.features.push_back(7);
    p6.features.push_back(9);
    p6.label = 0;
    dataset.push_back(p6);

    DataPoint p7;
    p7.features.push_back(6);
    p7.features.push_back(4);
    p7.features.push_back(5);
    p7.label = 1;
    dataset.push_back(p7);

    DataPoint p8;
    p8.features.push_back(5);
    p8.features.push_back(6);
    p8.features.push_back(7);
    p8.label = 0;
    dataset.push_back(p8);

    DataPoint p9;
    p9.features.push_back(7);
    p9.features.push_back(3);
    p9.features.push_back(4);
    p9.label = 1;
    dataset.push_back(p9);

    DataPoint p10;
    p10.features.push_back(4);
    p10.features.push_back(8);
    p10.features.push_back(6);
    p10.label = 0;
    dataset.push_back(p10);

    vector<int> testPoint(3);
    int k;

    cout << "==== KNN 逃出城市判斷系統（簡化版） ====" << endl;
    cout << "請輸入你自己的資料：" << endl;
    cout << "1. 周圍跟隨的人數 (0~10): ";
    cin >> testPoint[0];
    cout << "2. 猶豫程度 (0~10): ";
    cin >> testPoint[1];
    cout << "3. 群體信任度 (0~10): ";
    cin >> testPoint[2];
    cout << "請輸入 K 值: ";
    cin >> k;

    if (k <= 0) {
        cout << "K 值不合法！" << endl;
        return 0;
    }

    int result = knnClassify(dataset, testPoint, k);

    cout << "\n=== 最終結果 ===" << endl;
    if (result == 1) {
        cout << "預測結果：依照相似鄰居判斷，你較可能逃出這座城市。" << endl;
    } else {
        cout << "預測結果：依照相似鄰居判斷，你較可能沒有逃出這座城市。" << endl;
    }

    return 0;
}
