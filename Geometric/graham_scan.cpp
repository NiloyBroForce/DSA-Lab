#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};
// a->b= (b.x-a.x),(b.y,a.y), a->c=(c.x-a.x),(c.y-a.y)
/*
[
(b.x-a.x),(c.x-a.x)
(b.y,a.y),(c.y-a.y)
]
* */
Point p0;

int turn(Point a, Point b, Point c) {

    long long cross =
        1LL * (b.x - a.x) * (c.y - b.y)
        - 1LL * (b.y - a.y) * (c.x - b.x);

    if (cross > 0)
        return 1;       // counter-clockwise turn

    if (cross < 0)
        return -1;      // clockwise turn

    return 0;           // collinear
}


int polar_angle(Point a, Point b, Point c) {

    long long area =
        1LL * (b.x - a.x) * (c.y - a.y)
        - 1LL * (b.y - a.y) * (c.x - a.x);

    if (area > 0)
        return 1;

    if (area < 0)
        return -1;

    return 0;
}

long long distanceSq(Point a, Point b) {

    return 1LL * (a.x - b.x) * (a.x - b.x)
         + 1LL * (a.y - b.y) * (a.y - b.y);
}

bool compare(Point a, Point b) {

    int result = polar_angle(p0, a, b);

    if (result == 1)
        return true;

    if (result == -1)
        return false;

    return distanceSq(p0, a) < distanceSq(p0, b);
}

vector<Point> GrahamScan(vector<Point> points) {

    int n = points.size();

    if (n < 3)
        return points;

    int lowest = 0;

    for (int i = 1; i < n; i++) {

        if (points[i].y < points[lowest].y ||
            (points[i].y == points[lowest].y &&
             points[i].x < points[lowest].x)) {

            lowest = i;
        }
    }

    swap(points[0], points[lowest]);

    p0 = points[0];

    sort(points.begin() + 1, points.end(), compare);

    cout << "\nSorted Points:\n";

    for (Point p : points) {
        cout << "(" << p.x << ", " << p.y << ")\n";
    }

    stack<Point> S;

    S.push(points[0]);   // a
    S.push(points[1]);   // b


    for (int i = 2; i < n; i++) {

        Point c = points[i];

        // Keep checking the SAME c until
        // it can be safely pushed
        while (S.size() >= 2) {

            // ----------------------------------
            // b = top element
            // ----------------------------------
            Point b = S.top();
            S.pop();

            // ----------------------------------
            // a = second top element
            // ----------------------------------
            Point a = S.top();

            // ----------------------------------
            // Check whether ab -> bc
            // makes a counter-clockwise turn
            // ----------------------------------
            int result = turn(a, b, c);


            if (result == 1) {

                S.push(b);
                S.push(c);

                break;
            }
            else {

                // Clockwise or collinear
                // b is NOT part of convex hull

                // b has already been popped.
                // Now evaluate the SAME c
                // with the new top two points.

                continue;
            }
        }

        // If only one point remains,
        // push c
        if (S.size() == 1) {
            S.push(c);
        }
    }

    vector<Point> hull;

    while (!S.empty()) {

        hull.push_back(S.top());
        S.pop();
    }

    reverse(hull.begin(), hull.end());

    return hull;
}


int main() {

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
        {3, 3}
    };

    vector<Point> hull = GrahamScan(points);

    cout << "\nConvex Hull Points:\n";

    for (Point p : hull) {

        cout << "("
             << p.x << ", "
             << p.y << ")\n";
    }

    return 0;
}
