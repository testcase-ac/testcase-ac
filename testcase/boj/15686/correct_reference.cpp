#include<iostream>
#include<string>
#include<cmath>
#include<algorithm>
#include<vector>
#include<stack>
#include<queue>
#include<set>

using namespace std;

struct Pos
{
    int y, x;

    Pos operator-(const Pos pos) const
    {
        return { y - pos.y, x - pos.x };
    }

    int DistanceTo(const Pos& pos) const
    {
        Pos tmp = pos - *this;

        return abs(tmp.y) + abs(tmp.x);
    }
};

int GetAllDistance(const vector<Pos>& houses, const vector<Pos>& stores)
{
    int allDistance = 0;
    for (Pos house : houses)
    {
        int distance = 10000000;
        for (Pos store : stores)
            distance = min(distance, house.DistanceTo(store));
        allDistance += distance;
    }
    return allDistance;
}

void Rec(vector<Pos> stores, int before, int index, vector<Pos> tmpStores, vector<Pos> houses, int& minV)
{
    if (before == -1)
    {
        minV = min(minV, GetAllDistance(houses, tmpStores));
        return;
    }
    
    for (int i = index + 1; i < stores.size() - before; i++)
    {
        tmpStores.push_back(stores[i]);
        Rec(stores, before - 1, i, tmpStores, houses, minV);
        tmpStores.pop_back();
    }
}

int main()
{
    int n, m;
    cin >> n >> m;

    vector<Pos> houses;
    vector<Pos> stores;
    for (int y = 0; y < n; y++)
    {
        for (int x = 0; x < n; x++)
        {
            int num;
            cin >> num;
            
            if (num == 1)
                houses.push_back({ y, x });

            if (num == 2)
                stores.push_back({ y, x });
        }
    }

    int minV = 10000000;
    vector<Pos> tmpStores;
    Rec(stores, m - 1, -1, tmpStores, houses, minV);

    cout << minV;

    return 0;
}
