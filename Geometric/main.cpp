#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct Point
{
    int x, y;
};
// a->b= (b.x-a.x),(b.y,a.y), a->c=(c.x-a.x),(c.y-a.y)
/*
[
(b.x-a.x),(c.x-a.x)
(b.y,a.y),(c.y-a.y)
]
* */
int CCW(Point a, Point b, Point c)
{
    ll area =
        1LL * (b.x - a.x) * (c.y - a.y) - 1ll * (c.x - a.x) * (b.y - a.y);

    if (area > 0)
        return 1; // counter-clockwise

    else if (area < 0)
        return -1; // clockwise

    else
        return 0; // colinear
}
ll sqDistance(Point a, Point b)
{
    return 1ll * (b.x - a.x) * (b.x - a.x) + 1ll * (b.y - a.y) * (b.y - a.y);
}
Point low;

bool compare(Point a, Point b)
{
    int res = CCW(low, a, b);

    if (res == 1)
        return true;
    else if (res == -1)
        return false;

    return sqDistance(low, a) < sqDistance(low, b);
}

void GrahamScan(vector<Point> points)
{
    int n = points.size();

    if (n < 3)
        return;

    int lowest = 0;

    for (int i = 1; i < n; i++)
    {
        if (points[i].y < points[lowest].y or points[i].y == points[lowest].y and points[i].x < points[lowest].x)
            lowest = i;
    }
    swap(points[0], points[lowest]);
    low = points[0];
    sort(points.begin() + 1, points.end(), compare);

    stack<Point> st;

    st.push(points[0]);
    st.push(points[1]);
    for (int i = 2; i < n; i++)
    {
        Point c = points[i];
        
        while (st.size() >= 2)
        {
            Point b = st.top();
            st.pop();
            Point a = st.top();

            if (CCW(a, b, c) == 1)
            {
                st.push(b);
                break;
            }
        }
        st.push(c);
    }
    vector<Point> hull;

    while (!st.empty())
    {
        hull.push_back(st.top());
        st.pop();
    }
    reverse(hull.begin(), hull.end());

    for (auto [x, y] : hull)
        cout << x << ' ' << y << endl;
}

void JarvisMarch(vector<Point> points)
{
    int n = points.size();

    if (n < 3)
        return;

    int lowest = 0;

    for (int i = 1; i < n; i++)
    {
        if (points[i].y < points[lowest].y or points[i].y == points[lowest].y and points[i].x < points[lowest].x)
            lowest = i;
    }
    int i = lowest;
    vector<Point> hull;
    while (true)
    {
        Point a = points[i];
        hull.push_back(a);

        int j = (i + 1) % n;
        for (int k = 0; k < n; k++)
        {
            Point b = points[j];
            Point c = points[k];
            int res = CCW(a, b, c);
            if (res == 1)
            {
                j = k;
            }
            else if (res == 0 and sqDistance(a, b) < sqDistance(a, c))
                j = k;
        }
        i = j;
        if (i == lowest)
            break;
    }
    for (auto [x, y] : hull)
        cout << x << ' ' << y << endl;
}

int main()
{
    cout << "\nStart\n";

    vector<Point> points = {

        {0, 0},
        {2, 1},
        {4, 0},
        {5, 2},
        {4, 4},
        {2, 5},
        {0, 4},
        {1, 2},

        // Interior points
        {2, 2},
        {3, 2},
        {2, 3},
        {3, 3}};

    // GrahamScan(points);
    JarvisMarch(points);
}