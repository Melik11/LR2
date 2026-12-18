#include "input.hpp"

void rectangle(SVGDocumentBuilder& builder) {
    double x = number("Левая граница области (X)");
    double y = number("Верхняя граница области (Y)");
    double width = number("Ширина видимой области", 0.01);
    double height = number("Высота видимой области", 0.01);
    builder.setViewBox(x, y, width, height);

    double cx = number("Центр X");
    double cy = number("Центр Y");
    double w = number("Ширина фигуры", 0.01);
    double h = number("Высота фигуры", 0.01);
    auto rect = make_unique<Rect>(cx, cy, w, h);
    rect->rx = number("Скругление rx", 0, w/2);
    rect->ry = number("Скругление ry", 0, h/2);
    double angle = number("Угол в градусах", -360, 360);
    double dx = number("Сдвиг X");
    double dy = number("Сдвиг Y");
    double k = number("Масштаб", 0.01, 100);
    double beforeScaleX = cx / k - cx;
    double beforeScaleY = cy / k - cy;
    rect->transform = "translate(" + pairXY(dx, dy) + ") rotate("
        + num(angle) + " " + pairXY(cx, cy) + ") scale(" + num(k)
        + ") translate(" + pairXY(beforeScaleX, beforeScaleY) + ")";
    rect->stroke = color("Цвет контура");
    rect->fill = color("Заливка");
    rect->stroke_width = number("Толщина", 0, 1000);
    builder.add(move(rect));
}

void groups(SVGDocumentBuilder& builder, int w, int h) {
    int n = integer("Число уровней", 2, 40);
    double k = number("Масштаб следующей группы", 0.1, 1);
    double step = number("Шаг сдвига по обеим осям");
    double dx = number("Сдвиг X от центра");
    double dy = number("Сдвиг Y от центра");
    double angle = number("Угол главной группы", -360, 360);
    double side = min(w, h) * 0.68;
    unique_ptr<SVGElement> inside = make_unique<Circle>(0, 0, side / 4);
    inside->fill = "#ffbc52";

    for (int level = n; level >= 1; level--) {
        auto square = make_unique<Rect>(0, 0, side, side);
        if (level % 2 == 1) square->fill = "#164869";
        else square->fill = "#20a69b";

        auto group = make_unique<Group>();
        group->add(move(square));
        group->add(move(inside));

        if (level == 1) {
            group->transform = "translate(" + pairXY(w / 2.0 + dx, h / 2.0 + dy)
                             + ") rotate(" + num(angle) + ")";
            group->stroke = "white";
            group->stroke_width = side / 90;
        } else {
            group->transform = "translate(" + pairXY(step, step)
                             + ") rotate(12) scale(" + num(k) + ")";
        }
        inside = move(group);
    }
    builder.add(move(inside));
}

void curve(SVGDocumentBuilder& builder) {
    double x0 = number("Начало X");
    double y0 = number("Начало Y");
    double x1 = number("C: X1");
    double y1 = number("C: Y1");
    double x2 = number("C: X2");
    double y2 = number("C: Y2");
    double x3 = number("C: X3");
    double y3 = number("C: Y3");
    double x4 = number("Конец отрезка X");
    double y4 = number("Конец отрезка Y");
    double x5 = number("Q: управляющая X");
    double y5 = number("Q: управляющая Y");
    double x6 = number("Q: конечная X");
    double y6 = number("Q: конечная Y");

    auto path = make_unique<Path>();
    path->moveTo(x0, y0);
    path->cubicTo(x1, y1, x2, y2, x3, y3);
    path->lineTo(x4, y4);
    path->quadTo(x5, y5, x6, y6);
    if (integer("Замкнуть? 1 - да, 0 - нет", 0, 1)) {
        path->closePath();
    }

    path->stroke = color("Контур");
    path->fill = color("Заливка (none - без заливки)");
    path->stroke_width = number("Толщина", 0, 1000);
    double dash = number("Длина штриха (0 - сплошная)", 0);
    if (dash > 0) {
        double gap = number("Промежуток", 0.01);
        path->dash = pairXY(dash, gap);
    }
    string caps[] = {"butt","round","square"};
    string joins[] = {"miter","round","bevel"};
    int cap = integer("Концы: 0 - butt, 1 - round, 2 - square", 0, 2);
    int join = integer("Стыки: 0 - miter, 1 - round, 2 - bevel", 0, 2);
    path->cap = caps[cap];
    path->join = joins[join];
    builder.add(move(path));
}

string matrixInput() {
    while (true) {
        istringstream in(ask("Матрица a b c d e f через пробел (обычная: 1 0 0 1 0 0)"));
        double a, b, c, d, e, f;
        char extra;
        if (!(in >> a >> b >> c >> d >> e >> f) || in >> extra) {
            cout << "Введите шесть чисел через пробел.\n";
            continue;
        }
        if (max({abs(a), abs(b), abs(c), abs(d), abs(e), abs(f)}) > 100000) {
            cout << "Слишком большое число.\n";
            continue;
        }
        double det = a * d - b * c;
        if (abs(det) <= 1e-9) {
            cout << "Определитель слишком близок к нулю.\n";
            continue;
        }
        return "matrix(" + pairXY(a, b) + " " + pairXY(c, d) + " " + pairXY(e, f) + ")";
    }
}

string gradient(SVGDocumentBuilder& builder) {
    string id = gradientId();
    int dir = integer("1 - по горизонтали, 2 - по вертикали, 3 - по диагонали", 1, 3);
    string x2 = dir == 2 ? "0%" : "100%";
    string y2 = dir == 1 ? "0%" : "100%";
    string grad = "    <linearGradient" + attr("id", id)
        + " x1=\"0%\" y1=\"0%\"" + attr("x2", x2) + attr("y2", y2) + ">\n";
    int count = integer("Количество цветов", 3, 100);
    double offset = 0;
    for (int i = 1; i <= count; i++) {
        cout << "Цвет " << i << "\n";
        offset = number("Положение от предыдущего до 1", offset, 1);
        string c = color("Цвет", false);
        double opacity = number("Непрозрачность", 0, 1);
        grad += "      <stop" + attr("offset", num(offset)) + attr("stop-color", c)
              + attr("stop-opacity", num(opacity)) + "/>\n";
    }
    builder.addGradient(grad + "    </linearGradient>\n");
    return id;
}

void ornament(SVGDocumentBuilder& builder, int w, int h) {
    string id = gradient(builder);
    auto group = make_unique<Group>();
    group->transform = matrixInput();
    double x = w/2.0, y = h/2.0;
    double r = min(w, h) * 0.42;
    Path petal;
    petal.moveTo(x, y + r / 4);
    petal.cubicTo(x - r, y, x - r / 3, y - r, x, y - r);
    petal.cubicTo(x + r / 3, y - r, x + r, y, x, y + r / 4);
    petal.closePath();
    petal.fill = "url(#"+id+")";
    petal.opacity = 0.83;
    for (int i = 0; i < 4; i++) {
        petal.transform = "rotate(" + num(i*90) + " " + pairXY(x, y) + ")";
        group->add(petal.clone());
    }
    builder.add(move(group));
}

void saveFile(const SVGDocument& doc) {
    while (true) {
        string name = ask("Имя файла латиницей (например, pic.svg)");
        if (name.empty()) continue;
        if (name.size() < 4 || name.substr(name.size() - 4) != ".svg") {
            name += ".svg";
        }
        if (doc.save(name)) {
            cout << "Сохранено: " << name << "\n";
            return;
        }
        cout << "Не удалось записать файл. Проверьте имя и папку.\n";
    }
}

int menu() {
    cout << "\nЛР 2. Генератор SVG (C++17)\n";
    cout << "1. Прямоугольник с поворотом\n";
    cout << "2. Вложенные группы\n";
    cout << "3. Контур с кривыми Безье\n";
    cout << "4. Вариант 1. Орнамент с градиентом\n";
    cout << "0. Выход\n";
    return integer("Ваш выбор", 0, 4);
}

int main() {
    try {
        while (true) {
            int choice = menu();
            if (choice == 0) break;

            int w = integer("Ширина холста", 1, 10000);
            int h = integer("Высота холста", 1, 10000);
            SVGDocumentBuilder builder;
            builder.canvas(w, h);

            switch (choice) {
                case 1: rectangle(builder); break;
                case 2: groups(builder, w, h); break;
                case 3: curve(builder); break;
                case 4: ornament(builder, w, h); break;
            }

            SVGDocument doc = builder.build();
            saveFile(doc);
        }
    } catch (const char* message) {
        cout << message << "\n";
    }
    return 0;
}
