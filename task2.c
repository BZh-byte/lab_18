#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define WIDTH 80

static const char* weekday_ru(int wday)
{
    static const char* days[7] = {
        "воскресенье", "понедельник", "вторник", "среда",
        "четверг", "пятница", "суббота"
    };
    return (wday >= 0 && wday < 7) ? days[wday] : "неизвестно";
}

static const char* month_ru(int mon)
{
    static const char* months[12] = {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"
    };
    return (mon >= 0 && mon < 12) ? months[mon] : "неизвестно";
}

static const char* month_roman(int mon)
{
    static const char* roman[12] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };
    return (mon >= 0 && mon < 12) ? roman[mon] : "?";
}

static const char* season_ru(int mon)
{
    if (mon == 11 || mon == 0 || mon == 1) return "зима";
    if (mon >= 2 && mon <= 4) return "весна";
    if (mon >= 5 && mon <= 7) return "лето";
    return "осень";
}

static int days_in_month(int year, int mon)
{
    static const int mdays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    int leap = ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
    if (mon == 1 && leap) return 29;
    return mdays[mon];
}

static void print_centered_window(const char* text)
{
    char line[WIDTH + 1];
    int len = (int)strlen(text);
    if (len > WIDTH - 2) len = WIDTH - 2;

    int pad_left = (WIDTH - len) / 2;
    int pad_right = WIDTH - len - pad_left;

    for (int i = 0; i < pad_left; i++) line[i] = '*';
    memcpy(line + pad_left, text, (size_t)len);
    for (int i = 0; i < pad_right; i++) line[pad_left + len + i] = '*';
    line[WIDTH] = '\0';

    printf("%s\n", line);
}

int main(void)
{
    setlocale(LC_ALL, "Rus");

    time_t t = time(NULL);
    struct tm* mytime = localtime(&t);
    if (!mytime)
    {
        puts("error: localtime failed");
        return -1;
    }

    int year = mytime->tm_year + 1900;
    int mon = mytime->tm_mon;
    int mday = mytime->tm_mday;
    int yday = mytime->tm_yday + 1;
    int wday = mytime->tm_wday;

    printf("Московское время %02d:%02d:%02d\n\n",
           mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    char lines[12][160];
    sprintf(lines[0], "День недели: %s", weekday_ru(wday));
    sprintf(lines[1], "Дата: %02d.%02d.%04d", mday, mon + 1, year);
    sprintf(lines[2], "%d %s", mday, month_ru(mon));
    sprintf(lines[3], "сегодня %d-й день %d года", yday, year);

    int days_to_sun = (7 - wday) % 7;
    int hours_to_sun = (days_to_sun * 24) - mytime->tm_hour;
    if (hours_to_sun < 0) hours_to_sun = 0;
    sprintf(lines[4], "до воскресенья %d дней и %d часов",
            hours_to_sun / 24, hours_to_sun % 24);

    int now_min = mytime->tm_hour * 60 + mytime->tm_min;
    int pair1_start = 9 * 60;
    int diff_pair1 = (now_min >= pair1_start) ? (now_min - pair1_start) : 0;
    sprintf(lines[5], "с первой пары прошло %d часов %d минут",
            diff_pair1 / 60, diff_pair1 % 60);

    int months_to_ny = 11 - mon;
    int days_in_cur_m = days_in_month(year, mon);
    int days_to_ny = days_in_cur_m - mday;
    sprintf(lines[6], "до Нового года осталось %d месяцев и %d дней",
            months_to_ny, days_to_ny);

    int pair_end_sec = (10 * 3600) + (35 * 60);
    int now_sec = now_min * 60 + mytime->tm_sec;
    int rem_sec = (pair_end_sec > now_sec) ? (pair_end_sec - now_sec) : 0;
    sprintf(lines[7], "до конца пары %d минут и %d секунд",
            rem_sec / 60, rem_sec % 60);

    sprintf(lines[8], "до конца месяца %d дней, до конца года %d месяцев",
            days_to_ny, months_to_ny);
    sprintf(lines[9], "%s %d", month_roman(mon), year);
    sprintf(lines[10], "%s, %02d", season_ru(mon), year % 100);

    int season_day = mday;
    if (mon == 0) season_day = 31 + mday;
    else if (mon == 1) season_day = 31 + days_in_month(year, 0) + mday;
    else if (mon == 9) season_day = 30 + mday;
    else if (mon == 10) season_day = 30 + 31 + mday;
    sprintf(lines[11], "идет %d день %s", season_day, season_ru(mon));

    char border[WIDTH + 1];
    memset(border, '*', WIDTH);
    border[WIDTH] = '\0';
    printf("%s\n", border);
    for (int i = 0; i < 10; i++)
        print_centered_window(lines[i]);
    printf("%s\n\n", border);

    for (int i = 0; i < 12; i++)
        printf("%2d. %s\n", i + 1, lines[i]);

    return 0;
}
