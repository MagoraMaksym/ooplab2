#include "header.h"
#include <iostream>
#include <cmath>

using namespace std;

double cross(Point A, Point B, Point P) {
    return (B.x - A.x)*(P.y - A.y) - (B.y - A.y)*(P.x - A.x);
}

double Triangle::area() const {
    return fabs((A.x*(B.y-C.y) + B.x*(C.y-A.y) + C.x*(A.y-B.y))/2.0);
}

bool Triangle::contains(const Point &P) const {
    if (area() < 1e-9) return false;

    double d1 = cross(A,B,P);
    double d2 = cross(B,C,P);
    double d3 = cross(C,A,P);

    bool has_neg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    bool has_pos = (d1 > 0) || (d2 > 0) || (d3 > 0);

    return !(has_neg && has_pos);
}

bool Triangle::onEdge(const Point &P) const {
    double d1 = cross(A,B,P);
    double d2 = cross(B,C,P);
    double d3 = cross(C,A,P);

    return (fabs(d1) < 1e-9 || fabs(d2) < 1e-9 || fabs(d3) < 1e-9);
}

void run() {
    Triangle t;
    cout << "Enter the triangle cords: ";
    cin >> t.A.x >> t.A.y >> t.B.x >> t.B.y >> t.C.x >> t.C.y;

    if (t.area() < 1e-9) {
        cout << "Degenerate triangl" << "\n";
        return;
    }

    int n;
    cout << "Enter the snumber of points: ";
    cin >> n;

    for (int i=0; i<n; i++) {
        Point p;
        cin >> p.x >> p.y;

        if (t.contains(p)) {
            if (t.onEdge(p)) {
                cout << "On edge\n";
            } else {
                cout << "Inside\n";
            }
        } else {
            cout << "Outside\n";
        }
    }
}