#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_AIRLINES 100
#define MAX_NAME 50

typedef struct {
    char airline[MAX_NAME];
    char flight_number[20];
    float price;
    int duration; // in minutes
    char departure[10];
    char arrival[10];
} Flight;

// Heap sort functions
void swap(Flight *a, Flight *b) {
    Flight temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(Flight arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].price > arr[largest].price)
        largest = left;

    if (right < n && arr[right].price > arr[largest].price)
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(Flight arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

// Generate sample flight data
void generateFlights(Flight flights[], int *count, const char *from, const char *to) {
    const char *airlines[] = {"Air India", "IndiGo", "SpiceJet", "Vistara", "GoAir", "AirAsia"};
    int num_airlines = 6;
    
    srand(time(NULL));
    *count = 0;

    for (int i = 0; i < num_airlines; i++) {
        for (int j = 0; j < 2; j++) { // 2 flights per airline
            strcpy(flights[*count].airline, airlines[i]);
            sprintf(flights[*count].flight_number, "%s%d", airlines[i][0] == 'A' ? "AI" : "6E", 100 + rand() % 900);
            flights[*count].price = 2000 + (rand() % 10000);
            flights[*count].duration = 60 + (rand() % 300);
            strcpy(flights[*count].departure, "08:00");
            strcpy(flights[*count].arrival, "12:00");
            (*count)++;
        }
    }
}

// JSON output for web interface
void printJSON(Flight flights[], int count) {
    printf("Content-Type: application/json\n\n");
    printf("[\n");
    for (int i = 0; i < count; i++) {
        printf("  {\n");
        printf("    \"airline\": \"%s\",\n", flights[i].airline);
        printf("    \"flightNumber\": \"%s\",\n", flights[i].flight_number);
        printf("    \"price\": %.2f,\n", flights[i].price);
        printf("    \"duration\": %d,\n", flights[i].duration);
        printf("    \"departure\": \"%s\",\n", flights[i].departure);
        printf("    \"arrival\": \"%s\"\n", flights[i].arrival);
        printf("  }%s\n", i < count - 1 ? "," : "");
    }
    printf("]\n");
}

int main() {
    Flight flights[MAX_AIRLINES];
    int count = 0;

    // For CGI, read query parameters
    char *query = getenv("QUERY_STRING");
    char from[50] = "Delhi";
    char to[50] = "Mumbai";

    if (query != NULL) {
        // Parse query string (simplified)
        sscanf(query, "from=%49[^&]&to=%49s", from, to);
    }

    // Generate and sort flights
    generateFlights(flights, &count, from, to);
    heapSort(flights, count);

    // Output as JSON
    printJSON(flights, count);

    return 0;
}