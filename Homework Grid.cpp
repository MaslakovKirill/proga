/*Пусть заданы 𝑑𝑥 > 0 и 𝑑𝑦 > 0. Разобьём плоскость на прямоугольники с углами 
(𝑖 ⋅ 𝑑𝑥,𝑗 ⋅ 𝑑𝑦) − ((𝑖 +1)𝑑𝑥,(𝑗 +1)𝑑𝑦).Таким образом, каждой точке плоскости 
можно сопоставить индексы (𝑖,𝑗) ∈ ℤ2 прямоугольника, в котором она 
находится (только задать правило, куда относим границы). Поверх хеш
таблицы, отображающей индексы прямоугольника в набор точек на плоскости 
(𝑖, 𝑗) → {(𝑥𝑘,𝑦𝑘)} реализовать структуру геометрического поиска, позволяющую 
добавлять и удалять точки, а также быстро находить все точки, попавшие в 
прямоугольник с заданными углами (𝑥0,𝑦0) − (𝑥1,𝑦1). */
#include <iostream>
#include <vector>
#include <unordered_map>
#include <cmath>
using namespace std;

class Point{
    public:
    double x,y; //коорды точек
};
class Grid{
    double dx,dy;
    unordered_map<long long int, vector<Point>> cells;
    
    long long int MakeHash(int i,int j) {
        return ((long long)i << 32) | (unsigned int)j;
        }
    
    long long int MakeKey(double x,double y){
        int i = int(floor(x / dx));
        int j = int(floor(y / dy));
        return MakeHash(i, j);
    }
public:
    Grid(double dx1,double dy1){
        dx=dx1;
        dy=dy1;
    };
    
    void add(double x,double y){
        Point p= {x,y};
        long long int key=MakeKey(x,y);
        cells[key].push_back(p);
    };
    
    void del(double x,double y){
        long long int key=MakeKey(x,y);
        
         if (cells.find(key) == cells.end()) {
            cout<<"Точка ("<< x << ";"<<y<<") не найдена\n";
            return;
        }
         vector<Point>& points = cells[key];//ссылка на список точек в ячейке
         
         //проходимся по всем точкам в ячейке(прямоугольнике),пока не найдем нужную
         for (int k = 0; k < points.size(); k++) { 
            if (points[k].x == x and points[k].y == y) {
                points.erase(points.begin() + k);
                break;
            }
         }
    };
    
    vector<Point> search(double x0,double y0,double x1,double y1){
        vector<Point> result;
        int i_min = int(floor(x0 / dx)); 
        int i_max = int(floor(x1 / dx));
        int j_min = int(floor(y0 / dy));
        int j_max = int(floor(y1 / dy));
        
          // Перебираем только те ячейки, которые попали в этот диапазон
        for (int i = i_min; i <= i_max; i++) {
            for (int j = j_min; j <= j_max; j++) {
                long long key = MakeHash(i, j);
                 // Проверяем, есть ли такая ячейка в таблице
                auto it = cells.find(key);
                if (it == cells.end())continue;
                
                vector<Point>& points = it->second;
                // Проходим по всем точкам внутри найденной ячейки и дополнительно проверяем попали ли они в заданную ячейку
                for (int k = 0; k < points.size(); k++) {
                    Point p = points[k];
                    if (p.x >= x0 && p.x <= x1 && p.y >= y0 && p.y <= y1) result.push_back(p);
                }
            }
        }
        return result;
    };

    
};

int main() {
    Grid g(10.0, 10.0);
    g.add(2.0, 3.0);
    g.add(5.0, 5.0);
    g.add(15.0, 12.0);

    vector<Point> res = g.search(0.0, 0.0, 10.0, 10.0);
    cout << "Найдено точек в прямоугольнике [(0;0) ; (10;10)]: " << res.size() << "\n";

    g.del(5.0, 5.0);
    res = g.search(0.0, 0.0, 10.0, 10.0);
    cout << "После удаления точки (5;5): " << res.size() << "\n";

    g.del(13.0, 1.0);
    return 0;

}
#include <iostream>
#include <vector>
#include <unordered_map>
#include <cmath>
using namespace std;

class Point{
    public:
    double x,y; //коорды точек
};
class Grid{
    double dx,dy;
    unordered_map<long long int, vector<Point>> cells;
    
    long long int MakeHash(int i,int j) {
        return ((long long)i << 32) | (unsigned int)j;
        }
    
    long long int MakeKey(double x,double y){
        int i = int(floor(x / dx));
        int j = int(floor(y / dy));
        return MakeHash(i, j);
    }
public:
    Grid(double dx1,double dy1){
        dx=dx1;
        dy=dy1;
    };
    
    void add(double x,double y){
        Point p= {x,y};
        long long int key=MakeKey(x,y);
        cells[key].push_back(p);
    };
    
    void del(double x,double y){
        long long int key=MakeKey(x,y);
        
         if (cells.find(key) == cells.end()) {
            cout<<"Точка ("<< x << ";"<<y<<") не найдена\n";
            return;
        }
         vector<Point>& points = cells[key];//ссылка на список точек в ячейке
         
         //проходимся по всем точкам в ячейке(прямоугольнике),пока не найдем нужную
         for (int k = 0; k < points.size(); k++) { 
            if (points[k].x == x and points[k].y == y) {
                points.erase(points.begin() + k);
                break;
            }
         }
    };
    
    vector<Point> search(double x0,double y0,double x1,double y1){
        vector<Point> result;
        int i_min = int(floor(x0 / dx)); 
        int i_max = int(floor(x1 / dx));
        int j_min = int(floor(y0 / dy));
        int j_max = int(floor(y1 / dy));
        
          // Перебираем только те ячейки, которые попали в этот диапазон
        for (int i = i_min; i <= i_max; i++) {
            for (int j = j_min; j <= j_max; j++) {
                long long key = MakeHash(i, j);
                 // Проверяем, есть ли такая ячейка в таблице
                auto it = cells.find(key);
                if (it == cells.end())continue;
                
                vector<Point>& points = it->second;
                // Проходим по всем точкам внутри найденной ячейки и дополнительно проверяем попали ли они в заданную ячейку
                for (int k = 0; k < points.size(); k++) {
                    Point p = points[k];
                    if (p.x >= x0 && p.x <= x1 && p.y >= y0 && p.y <= y1) result.push_back(p);
                }
            }
        }
        return result;
    };

    
};

int main() {
    Grid g(10.0, 10.0);
    g.add(2.0, 3.0);
    g.add(5.0, 5.0);
    g.add(15.0, 12.0);

    vector<Point> res = g.search(0.0, 0.0, 10.0, 10.0);
    cout << "Найдено точек в прямоугольнике [(0;0) ; (10;10)]: " << res.size() << "\n";

    g.del(5.0, 5.0);
    res = g.search(0.0, 0.0, 10.0, 10.0);
    cout << "После удаления точки (5;5): " << res.size() << "\n";

    g.del(13.0, 1.0);
    return 0;

}
