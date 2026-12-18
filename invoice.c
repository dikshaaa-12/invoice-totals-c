/*
 * invoice.c - Calculate invoice totals in integer cents.
 * Input : CSV file with header: item_id,name,quantity,unit_price,stock
 * Assumption: unit_price is ALREADY in cents (105 = $1.05).
 * Data is synthetic (practice only).
 */
#include <stdio.h>
#include <string.h>

#define LINE_SIZE 256

/* Print cents as dollars, e.g. 38710 -> 387.10 (integer math only) */
static void print_money(long long cents)
{
    printf("%lld.%02lld", cents / 100, cents % 100);
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input.csv>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open file '%s'\n", argv[1]);
        return 1;
    }

    char line[LINE_SIZE];
    int line_no = 0;
    int valid_rows = 0;
    int bad_rows = 0;
    long long grand_total = 0;

    /* Read header line */
    if (fgets(line, sizeof line, fp) == NULL) {
        fprintf(stderr, "ERROR: file is empty (no header)\n");
        fclose(fp);
        return 1;
    }
    line_no = 1;

    printf("%-10s %-10s %5s %10s %12s\n",
           "item_id", "name", "qty", "price", "line_total");

    while (fgets(line, sizeof line, fp) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';   /* remove newline */
        if (line[0] == '\0') continue;        /* skip blank lines */

        char item_id[32], name[32], extra;
        long long qty, price, stock;
        int n = sscanf(line, "%31[^,],%31[^,],%lld,%lld,%lld%c",
                       item_id, name, &qty, &price, &stock, &extra);

        if (n != 5) {
            fprintf(stderr, "ERROR line %d: expected 5 valid fields: '%s'\n",
                    line_no, line);
            bad_rows++;
            continue;
        }
        if (qty < 0 || price < 0 || stock < 0) {
            fprintf(stderr, "ERROR line %d: negative value not allowed: '%s'\n",
                    line_no, line);
            bad_rows++;
            continue;
        }

        long long line_total = qty * price;
        grand_total += line_total;
        valid_rows++;
        printf("%-10s %-10s %5lld %10lld %12lld\n",
               item_id, name, qty, price, line_total);
    }
    fclose(fp);

    if (valid_rows == 0) {
        fprintf(stderr, "ERROR: no valid data rows found\n");
        return 1;
    }

    printf("\nValid rows : %d\n", valid_rows);
    printf("Rejected   : %d\n", bad_rows);
    printf("GRAND TOTAL: %lld cents ($", grand_total);
    print_money(grand_total);
    printf(")\n");

    return bad_rows > 0 ? 2 : 0;
}
