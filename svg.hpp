#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
using namespace std;

inline string num(double x) {
    ostringstream s;
    s.precision(12);
    s << x;
    return s.str();
}

inline string pairXY(double x, double y) {
    return num(x) + " " + num(y);
}

inline string attr(string name, string value) {
    if (value.empty()) return "";
    return " " + name + "=\"" + value + "\"";
}

class SVGElement {
public:
    string id, className, fill, stroke, transform;
    double stroke_width = -1, opacity = 1;

    string style() const {
        string s = attr("id", id) + attr("class", className);
        s += attr("fill", fill) + attr("stroke", stroke);
        if (stroke_width >= 0) s += attr("stroke-width", num(stroke_width));
        if (opacity != 1) s += attr("opacity", num(opacity));
        return s + attr("transform", transform);
    }

    virtual string render(size_t indent = 0) const = 0;
    virtual unique_ptr<SVGElement> clone() const = 0;
    virtual ~SVGElement() = default;
};

class Rect : public SVGElement {
public:
    double x, y, w, h, rx = 0, ry = 0;

    Rect(double cx, double cy, double width, double height) {
        w = width;
        h = height;
        x = cx - w / 2;
        y = cy - h / 2;
    }
    string render(size_t indent) const override {
        string tag = string(indent, ' ') + "<rect";
        tag += attr("x", num(x)) + attr("y", num(y));
        tag += attr("width", num(w)) + attr("height", num(h));
        tag += attr("rx", num(rx)) + attr("ry", num(ry));
        return tag + style() + "/>\n";
    }
    unique_ptr<SVGElement> clone() const override {
        return make_unique<Rect>(*this);
    }
};

class Circle : public SVGElement {
public:
    double x, y, r;
    Circle(double cx, double cy, double radius) : x(cx), y(cy), r(radius) {}
    string render(size_t n) const override {
        return string(n, ' ') + "<circle" + attr("cx", num(x))
            + attr("cy", num(y)) + attr("r", num(r)) + style() + "/>\n";
    }
    unique_ptr<SVGElement> clone() const override {
        return make_unique<Circle>(*this);
    }
};

class Line : public SVGElement {
public:
    double x1, y1, x2, y2;
    Line(double a, double b, double c, double d) : x1(a), y1(b), x2(c), y2(d) {}
    string render(size_t n) const override {
        return string(n, ' ') + "<line" + attr("x1", num(x1)) + attr("y1", num(y1))
            + attr("x2", num(x2)) + attr("y2", num(y2)) + style() + "/>\n";
    }
    unique_ptr<SVGElement> clone() const override {
        return make_unique<Line>(*this);
    }
};

class Polyline : public SVGElement {
    string points;
public:
    void add(double x, double y) {
        if (!points.empty()) points += " ";
        points += pairXY(x, y);
    }
    string render(size_t n) const override {
        return string(n, ' ') + "<polyline" + attr("points", points) + style() + "/>\n";
    }
    unique_ptr<SVGElement> clone() const override {
        return make_unique<Polyline>(*this);
    }
};

class Path : public SVGElement {
    string d;
public:
    string dash, cap, join;
    Path& moveTo(double x, double y) {
        d += "M " + pairXY(x, y);
        return *this;
    }
    Path& lineTo(double x, double y) {
        d += " L " + pairXY(x, y);
        return *this;
    }
    Path& cubicTo(double x1, double y1, double x2, double y2, double x, double y) {
        d += " C " + pairXY(x1, y1) + " " + pairXY(x2, y2) + " " + pairXY(x, y);
        return *this;
    }
    Path& quadTo(double x1, double y1, double x, double y) {
        d += " Q " + pairXY(x1, y1) + " " + pairXY(x, y);
        return *this;
    }
    Path& closePath() {
        d += " Z";
        return *this;
    }
    string render(size_t n) const override {
        return string(n, ' ') + "<path" + attr("d", d) + style()
            + attr("stroke-dasharray", dash) + attr("stroke-linecap", cap)
            + attr("stroke-linejoin", join) + "/>\n";
    }
    unique_ptr<SVGElement> clone() const override {
        return make_unique<Path>(*this);
    }
};

class Group : public SVGElement {
    vector<unique_ptr<SVGElement>> children;
public:
    void add(unique_ptr<SVGElement> item) {
        children.push_back(move(item));
    }
    string render(size_t n) const override {
        string spaces(n, ' ');
        string s = spaces + "<g" + style() + ">\n";
        for (const auto& item : children)
            s += item->render(n + 2);
        return s + spaces + "</g>\n";
    }
    unique_ptr<SVGElement> clone() const override {
        auto copy = make_unique<Group>();
        copy->id = id;
        copy->className = className;
        copy->fill = fill;
        copy->stroke = stroke;
        copy->stroke_width = stroke_width;
        copy->opacity = opacity;
        copy->transform = transform;
        for (const auto& item : children)
            copy->add(item->clone());
        return copy;
    }
};

class SVGDocument {
public:
    int width = 800, height = 600;
    string viewBox, defs;
    vector<unique_ptr<SVGElement>> items;

    bool save(string name) const {
        ofstream file(name);
        if (!file) return false;
        file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
        file << "<svg xmlns=\"http://www.w3.org/2000/svg\""
             << attr("width", num(width)) << attr("height", num(height))
             << attr("viewBox", viewBox) << ">\n";
        file << "  <defs>\n" << defs << "  </defs>\n";
        for (const auto& item : items)
            file << item->render(2);
        file << "</svg>\n";
        file.close();
        return !file.fail();
    }
};

class SVGDocumentBuilder {
    SVGDocument doc;
public:
    void canvas(int w, int h) {
        doc.width = w;
        doc.height = h;
        setViewBox(0, 0, w, h);
    }
    void setViewBox(double x, double y, double w, double h) {
        doc.viewBox = pairXY(x, y) + " " + pairXY(w, h);
    }
    void addGradient(string gradient) {
        doc.defs += gradient;
    }
    void add(unique_ptr<SVGElement> item) {
        doc.items.push_back(move(item));
    }
    SVGDocument build() {
        return move(doc);
    }
};
