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
int CCW(Point a, Point b, Point c) {

    long long area =
        1LL * (b.x - a.x) * (c.y - a.y)
        - 1LL * (b.y - a.y) * (c.x - a.x);

    if (area < 0)
        return -1;     // clockwise

    if (area > 0)
        return 1;      // counter-clockwise

    return 0;          // collinear
}

// Squared distance
long long distanceSq(Point a, Point b) {

    return 1LL * (a.x - b.x) * (a.x - b.x)
         + 1LL * (a.y - b.y) * (a.y - b.y);
}


void JarvisMarch(vector<Point> points) {

    int n = points.size();

    if (n < 3) {
        cout << "Convex hull cannot be formed.\n";
        return;
    }

    vector<Point> hull;

    int leftmost = 0;

    for (int i = 1; i < n; i++) {

        if (points[i].x < points[leftmost].x ||
            (points[i].x == points[leftmost].x &&
             points[i].y < points[leftmost].y)) {

            leftmost = i;
        }
    }

    // Start from the leftmost point
    int p = leftmost;

    do {

    hull.push_back(points[p]);

    int q = (p + 1) % n;

    for (int i = 0; i < n; i++) {

        int result = CCW(points[p], points[q], points[i]);

        // Counter-clockwise
        if (result == 1) {
            q = i;
        }

        // Collinear → choose farther point
        else if (result == 0 &&
                 distanceSq(points[p], points[i]) >
                 distanceSq(points[p], points[q])) {

            q = i;
        }
    }

    p = q;

} while (p != leftmost);

    cout << "\nConvex Hull Points:\n";

    for (Point p : hull) {
        cout << "(" << p.x << ", " << p.y << ")\n";
    }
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



    JarvisMarch(points);

    return 0;
}
