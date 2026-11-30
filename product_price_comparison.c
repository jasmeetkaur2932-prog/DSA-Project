#include <stdio.h>
#include <string.h>

struct Product {
    char name[30];
    float price;
};

struct Product p[50];
int n = 0;

// Add product
void add() {
    if (n == 50) {
        printf("Product list is full!\n");
        return;
    }

    printf("Enter name: ");
    scanf("%29s", p[n].name);

    printf("Enter price: ");
    if (scanf("%f", &p[n].price) != 1 || p[n].price < 0) {
        printf("Invalid price!\n");
        while (getchar() != '\n');
        return;
    }

    n++;
    printf("Product added!\n");
}

// Display products
void display() {
    int i;

    if (n == 0) {
        printf("No products available!\n");
        return;
    }

    for (i = 0; i < n; i++)
        printf("%s - Rs. %.2f\n", p[i].name, p[i].price);
}

// Search product
void search() {
    char name[30];
    int i, found = 0;

    printf("Enter name: ");
    scanf("%29s", name);

    for (i = 0; i < n; i++) {
        if (strcmp(p[i].name, name) == 0) {
            printf("%s - Rs. %.2f\n", p[i].name, p[i].price);
            found = 1;
        }
    }

    if (!found)
        printf("Product not found!\n");
}

// Insertion Sort: Low to High
void insertionSort() {
    int i, j;
    struct Product key;

    for (i = 1; i < n; i++) {
        key = p[i];
        j = i - 1;

        while (j >= 0 && p[j].price > key.price) {
            p[j + 1] = p[j];
            j--;
        }

        p[j + 1] = key;
    }

    display();
}

// Quick Sort: High to Low
void quickSort(int low, int high) {
    if (low >= high) return;

    int i = low, j = high;
    float pivot = p[(low + high) / 2].price;
    struct Product temp;

    while (i <= j) {
        while (p[i].price > pivot) i++;
        while (p[j].price < pivot) j--;

        if (i <= j) {
            temp = p[i];
            p[i] = p[j];
            p[j] = temp;
            i++;
            j--;
        }
    }

    if (low < j) quickSort(low, j);
    if (i < high) quickSort(i, high);
}

// Find cheapest product
void cheapest() {
    int i, min = 0;

    if (n == 0) {
        printf("No products available!\n");
        return;
    }

    for (i = 1; i < n; i++)
        if (p[i].price < p[min].price)
            min = i;

    printf("Cheapest: %s - Rs. %.2f\n",
           p[min].name, p[min].price);
}

int main() {
    int ch;

    do {
        printf("\n1.Add  2.Display  3.Search\n");
        printf("4.Low to High  5.High to Low\n");
        printf("6.Cheapest  0.Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &ch) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (ch) {
            case 1: add(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4:
                if (n == 0) printf("No products!\n");
                else insertionSort();
                break;
            case 5:
                if (n == 0) printf("No products!\n");
                else {
                    quickSort(0, n - 1);
                    display();
                }
                break;
            case 6: cheapest(); break;
            case 0: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (ch != 0);

    return 0;
}