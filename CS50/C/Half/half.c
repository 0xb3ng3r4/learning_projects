#include <stdio.h>
#include <cs50.h>

int main(void)
{
    float pbt;
    float tax;
    float tip;
    float ttl;
    float taxp;
    float tipp;
    float atx;
    float all;
    float rtx;

    pbt = get_float("Price before tax & tip: ");
    tax = get_float("Sale tax: ");
    tip = get_float("Tip percent: ");

    taxp = ((tax) / 100);
    tipp = ((tip) / 100);
    atx = (taxp + tipp);
    rtx = (1 - atx);

    ttl = ((pbt) * (rtx));
    all = (ttl / 2);

    printf("You will owe $%.2f each!\n", all);
}