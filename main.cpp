//Toba Mohaqqeq
//COMSC -210
//Lab 11

 //**This program creates a dynamic array of brands, each with a name, category, and ratings. It then outputs the brands and their ratings, and optionally sorts the brands by average rating.**

#include <iostream>
#include <string>
using namespace std;

// Struct to show and  represent a Brand
struct Brand {
    string name;       // Brand's name
    string category;   // Product category
    double* ratings;   //  number of ratings(dynamic array)
    int nrRatings;     // Number of ratings

    // it cleans up memory after it's been used.
    ~Brand() {
        if (ratings) {
            delete [] ratings;
            ratings = nullptr;
        }
    }

    // Function to calculate average rating
    double averageRating() const {
        if (nrRatings == 0) return 0.0;
        double sum = 0;
        for (int i = 0; i < nrRatings; i++)
            sum += ratings[i];
        return sum / nrRatings;
    }
};

// Function prototypes
void inputBrand(Brand* bptr, int index);
void displayBrand(const Brand* bptr);
void displaySortedBrands(Brand* brands, int n);

int main() {
    int NR_BRANDS;
    cout << "How many brands do you want to enter? ";
    cin >> NR_BRANDS;
    cin.ignore(); // clear newline

    // Dynamic array of structs
    Brand* brands = new Brand[NR_BRANDS];

    // Input each brand
    for (int i = 0; i < NR_BRANDS; i++)
        inputBrand(&brands[i], i+1);

    // Display all brands
    cout << "\n***Brand Summary***\n";
    for (int i = 0; i < NR_BRANDS; i++)
        displayBrand(&brands[i]);

    // Display brands sorted by average rating (high to low)
    displaySortedBrands(brands, NR_BRANDS);

    // Free dynamic array of structs
    delete [] brands;

    return 0;
}

// Input data for one brand
void inputBrand(Brand* bptr, int index) {
    cout << "\nInput data for Brand #" << index << ":\n";
    cout << "Name: ";
    getline(cin, bptr->name);
    cout << "Category: ";
    getline(cin, bptr->category);
    cout << "How many ratings for this brand? ";
    cin >> bptr->nrRatings;

    bptr->ratings = new double[bptr->nrRatings];
    for (int i = 0; i < bptr->nrRatings; i++) {
        cout << "Rating #" << i+1 << ": ";
        cin >> bptr->ratings[i];
    }
    cin.ignore(); // clear newline
}

// Display one brand
void displayBrand(const Brand* bptr) {
    cout << "Brand: " << bptr->name
         << " | Category: " << bptr->category
         << " | Ratings: ";
    if (bptr->nrRatings == 0)
        cout << "No ratings yet";
    else {
        for (int i = 0; i < bptr->nrRatings; i++)
            cout << bptr->ratings[i] << " ";
    }
    cout << " | Average: " << bptr->averageRating() << endl;
}

// Sort and display brands by average rating
void displaySortedBrands(Brand* brands, int n) {
    // Sort brands by average rating (high to low)
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (brands[j].averageRating() < brands[j+1].averageRating()) {
                Brand temp = brands[j];
                brands[j] = brands[j+1];
                brands[j+1] = temp;
            }
        }
    }

    cout << "\n***Brands Sorted by Average Rating (High → Low)***\n";
    for (int i = 0; i < n; i++)
        displayBrand(&brands[i]);
}
