#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

struct point {
    float x;
    float y;
    char name;
};

typedef struct point Point;

void put_point(Point z);
float dist(Point z, Point w);
Point midpoint(Point z, Point w);
int quadrant(Point z);

int main(void)
{
    setlocale(LC_ALL, "Rus");

    Point a = { 1.f, 2.f, 'A' };
    Point b;
    b.name = 'B';
    b.x = 5.f;
    b.y = -3.f;

    printf("Исходные точки:\n");
    put_point(a);
    printf("\n");
    put_point(b);
    printf("\n");

    printf("Расстояние между точками: %.3f\n", dist(a, b));

    Point mid = midpoint(a, b);
    mid.name = 'M';
    printf("Середина отрезка: ");
    put_point(mid);
    printf("\n");

    Point u, v;
    printf("Введите координаты первой точки (x y): ");
    scanf("%f %f", &u.x, &u.y);
    u.name = 'U';

    printf("Введите координаты второй точки (x y): ");
    scanf("%f %f", &v.x, &v.y);
    v.name = 'V';

    Point uv_mid = midpoint(u, v);
    uv_mid.name = 'S';
    printf("Средняя точка введенных точек: ");
    put_point(uv_mid);
    printf("\n");

    printf("Четверть точки A: %d\n", quadrant(a));
    printf("Четверть точки B: %d\n", quadrant(b));
    printf("Четверть средней точки S: %d\n", quadrant(uv_mid));

    return 0;
}

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    float dx = w.x - z.x;
    float dy = w.y - z.y;
    return sqrtf(dx * dx + dy * dy);
}

Point midpoint(Point z, Point w)
{
    Point m;
    m.name = 'M';
    m.x = (z.x + w.x) * 0.5f;
    m.y = (z.y + w.y) * 0.5f;
    return m;
}

int quadrant(Point z)
{
    if (z.x > 0.f && z.y > 0.f) return 1;
    if (z.x < 0.f && z.y > 0.f) return 2;
    if (z.x < 0.f && z.y < 0.f) return 3;
    if (z.x > 0.f && z.y < 0.f) return 4;
    return 0;
}
