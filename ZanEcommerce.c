#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Artist Node for Linked List
struct ArtistNode {
    char name[50];
    char password[50];
    char email[50];
    char phone[20];
    struct ArtistNode* next;
};

// Customer Node for Linked List
struct CustomerNode {
    char name[50];
    char password[50];
    char email[50];
    char phone[20];
    struct CustomerNode* next;
};

// Artwork Node for Linked List
struct ArtworkNode {
    char title[100];
    char artistEmail[50];
    char description[200];
    float price;
    int artworkID;
    struct ArtworkNode* next;
};

// Order Node for Linked List
struct OrderNode {
    int orderID;
    char customerEmail[50];
    char artistEmail[50];
    char artworkTitle[100];
    int artworkID;
    float totalPrice;
    int quantity;
    struct OrderNode* next;
};

// Global head pointers for linked lists
struct ArtistNode* artistHead = NULL;
struct CustomerNode* customerHead = NULL;
struct ArtworkNode* artworkHead = NULL;
struct OrderNode* orderHead = NULL;
int nextArtworkID = 1;
int nextOrderID = 1;

// Function to add Artist (Signup)
void signupArtist() {
    // malloc() - Allocates memory for new artist node
    struct ArtistNode* newArtist = (struct ArtistNode*)malloc(sizeof(struct ArtistNode));
    
    printf("\n=== Artist Signup ===\n");
    printf("Enter Name: ");
    scanf("%s", newArtist->name);
    printf("Enter Email: ");
    scanf("%s", newArtist->email);
    printf("Enter Phone: ");
    scanf("%s", newArtist->phone);
    printf("Enter Password: ");
    scanf("%s", newArtist->password);
    
    newArtist->next = artistHead;
    artistHead = newArtist;
    
    printf("\nArtist registered successfully!\n");
}

// Function to add Customer (Signup)
void signupCustomer() {
    // malloc() - Allocates memory for new customer node
    struct CustomerNode* newCustomer = (struct CustomerNode*)malloc(sizeof(struct CustomerNode));
    
    printf("\n=== Customer Signup ===\n");
    printf("Enter Name: ");
    scanf("%s", newCustomer->name);
    printf("Enter Email: ");
    scanf("%s", newCustomer->email);
    printf("Enter Phone: ");
    scanf("%s", newCustomer->phone);
    printf("Enter Password: ");
    scanf("%s", newCustomer->password);
    
    newCustomer->next = customerHead;
    customerHead = newCustomer;
    
    printf("\nCustomer registered successfully!\n");
}

// Function to add Artwork (only for logged-in artist)
void addArtwork(char artistEmail[]) {
    // malloc() - Allocates memory for new artwork node
    struct ArtworkNode* newArtwork = (struct ArtworkNode*)malloc(sizeof(struct ArtworkNode));
    
    printf("\n=== Add New Artwork ===\n");
    printf("Enter Artwork Title: ");
    // scanf(" %[^\n]") - Reads string including spaces until newline
    scanf(" %[^\n]", newArtwork->title);
    printf("Enter Description: ");
    scanf(" %[^\n]", newArtwork->description);
    printf("Enter Price: ");
    scanf("%f", &newArtwork->price);
    
    // strcpy() - Copies artistEmail string to newArtwork->artistEmail
    strcpy(newArtwork->artistEmail, artistEmail);
    newArtwork->artworkID = nextArtworkID++;
    newArtwork->next = artworkHead;
    artworkHead = newArtwork;
    
    printf("\nArtwork added successfully! Artwork ID: %d\n", newArtwork->artworkID);
}

// Function to display all artworks
void displayAllArtworks() {
    struct ArtworkNode* temp = artworkHead;
    
    if(temp == NULL) {
        printf("\nNo artworks available.\n");
        return;
    }
    
    printf("\n========== All Artworks ==========\n");
    while(temp != NULL) {
        printf("\nID: %d\n", temp->artworkID);
        printf("Title: %s\n", temp->title);
        printf("Artist: %s\n", temp->artistEmail);
        printf("Description: %s\n", temp->description);
        printf("Price: $%.2f\n", temp->price);
        printf("-----------------------------------\n");
        temp = temp->next;
    }
}

// Function to display artist's own artworks
void displayMyArtworks(char artistEmail[]) {
    struct ArtworkNode* temp = artworkHead;
    int found = 0;
    
    printf("\n========== My Artworks ==========\n");
    while(temp != NULL) {
        // strcmp() - Compares two strings, returns 0 if equal
        if(strcmp(temp->artistEmail, artistEmail) == 0) {
            printf("\nID: %d\n", temp->artworkID);
            printf("Title: %s\n", temp->title);
            printf("Description: %s\n", temp->description);
            printf("Price: $%.2f\n", temp->price);
            printf("-----------------------------------\n");
            found = 1;
        }
        temp = temp->next;
    }
    
    if(!found) {
        printf("\nYou have no artworks yet.\n");
    }
}

// Function to delete artwork by ID
void deleteArtwork(char artistEmail[]) {
    int artworkID;
    printf("\nEnter Artwork ID to Delete: ");
    scanf("%d", &artworkID);
    
    struct ArtworkNode* temp = artworkHead;
    struct ArtworkNode* prev = NULL;
    
    while(temp != NULL) {
        if(temp->artworkID == artworkID) {
            // Check if artwork belongs to this artist
            // strcmp() - Compares strings, != 0 means not equal
            if(strcmp(temp->artistEmail, artistEmail) != 0) {
                printf("\n✗ You can only delete your own artworks!\n");
                return;
            }
            
            if(prev == NULL) {
                artworkHead = temp->next;
            } else {
                prev->next = temp->next;
            }
            // free() - Releases allocated memory back to system
            free(temp);
            printf("\n✓ Artwork deleted successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    
    printf("\nArtwork not found!\n");
}

// Function to search artwork by title
void searchArtwork() {
    char searchTitle[100];
    printf("\nEnter Artwork Title to Search: ");
    // scanf(" %[^\n]") - Reads string with spaces
    scanf(" %[^\n]", searchTitle);
    
    struct ArtworkNode* temp = artworkHead;
    int found = 0;
    
    printf("\n========== Search Results ==========\n");
    while(temp != NULL) {
        // strstr() - Finds substring in string, returns NULL if not found
        if(strstr(temp->title, searchTitle) != NULL) {
            printf("\nID: %d\n", temp->artworkID);
            printf("Title: %s\n", temp->title);
            printf("Artist: %s\n", temp->artistEmail);
            printf("Description: %s\n", temp->description);
            printf("Price: $%.2f\n", temp->price);
            printf("-----------------------------------\n");
            found = 1;
        }
        temp = temp->next;
    }
    
    if(!found) {
        printf("\nNo artworks found with that title.\n");
    }
}

// Bubble Sort - Repeatedly compare adjacent elements and swap if out of order
void sortArtworksByPrice() {
    if(artworkHead == NULL || artworkHead->next == NULL) {
        printf("\nNot enough artworks to sort.\n");
        return;
    }
    
    int swapped;
    struct ArtworkNode* ptr1;
    struct ArtworkNode* ptr2 = NULL;
    
    do {
        swapped = 0; // optimization flag
        ptr1 = artworkHead;
        
        while(ptr1->next != ptr2) {
            if(ptr1->price > ptr1->next->price) {
                // Swap adjacent elements
                char tempTitle[100], tempArtist[50], tempDesc[200];
                float tempPrice;
                int tempID;
                
                // strcpy() - Copies strings (cannot use = for strings in C)
                strcpy(tempTitle, ptr1->title);
                strcpy(tempArtist, ptr1->artistEmail);
                strcpy(tempDesc, ptr1->description);
                tempPrice = ptr1->price;
                tempID = ptr1->artworkID;
                
                strcpy(ptr1->title, ptr1->next->title);
                strcpy(ptr1->artistEmail, ptr1->next->artistEmail);
                strcpy(ptr1->description, ptr1->next->description);
                ptr1->price = ptr1->next->price;
                ptr1->artworkID = ptr1->next->artworkID;
                
                strcpy(ptr1->next->title, tempTitle);
                strcpy(ptr1->next->artistEmail, tempArtist);
                strcpy(ptr1->next->description, tempDesc);
                ptr1->next->price = tempPrice;
                ptr1->next->artworkID = tempID;
                
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        ptr2 = ptr1;
        
        if(!swapped) break; // array is already sorted
        
    } while(swapped);
    
    printf("\nArtworks sorted by price (Low to High) using Bubble Sort\n");
    displayAllArtworks();
}

// Function for customer to place order
void placeOrder(char customerEmail[]) {
    int artworkID, quantity;
    
    displayAllArtworks();
    
    printf("\nEnter Artwork ID to order: ");
    scanf("%d", &artworkID);
    
    // Find the artwork
    struct ArtworkNode* artwork = artworkHead;
    while(artwork != NULL) {
        if(artwork->artworkID == artworkID) {
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            
            if(quantity <= 0) {
                printf("\n✗ Invalid quantity!\n");
                return;
            }
            
            // Create new order
            // malloc() - Allocates memory for new order
            struct OrderNode* newOrder = (struct OrderNode*)malloc(sizeof(struct OrderNode));
            newOrder->orderID = nextOrderID++;
            // strcpy() - Copies email and title strings to order
            strcpy(newOrder->customerEmail, customerEmail);
            strcpy(newOrder->artistEmail, artwork->artistEmail);
            strcpy(newOrder->artworkTitle, artwork->title);
            newOrder->artworkID = artworkID;
            newOrder->quantity = quantity;
            newOrder->totalPrice = artwork->price * quantity;
            newOrder->next = orderHead;
            orderHead = newOrder;
            
            printf("\nOrder placed successfully!\n");
            printf("Order ID: %d\n", newOrder->orderID);
            printf("Total Price: $%.2f\n", newOrder->totalPrice);
            return;
        }
        artwork = artwork->next;
    }
    
    printf("\n✗ Artwork not found!\n");
}

// Function for customer to view their orders
void viewMyOrders(char customerEmail[]) {
    struct OrderNode* temp = orderHead;
    int found = 0;
    
    printf("\n========== My Orders ==========\n");
    while(temp != NULL) {
        // strcmp() - Compares customer emails, returns 0 if match
        if(strcmp(temp->customerEmail, customerEmail) == 0) {
            printf("\nOrder ID: %d\n", temp->orderID);
            printf("Artwork: %s (ID: %d)\n", temp->artworkTitle, temp->artworkID);
            printf("Artist: %s\n", temp->artistEmail);
            printf("Quantity: %d\n", temp->quantity);
            printf("Total Price: $%.2f\n", temp->totalPrice);
            printf("-----------------------------------\n");
            found = 1;
        }
        temp = temp->next;
    }
    
    if(!found) {
        printf("\nYou have no orders yet.\n");
    }
}

// Function for artist to view received orders
void viewReceivedOrders(char artistEmail[]) {
    struct OrderNode* temp = orderHead;
    int found = 0;
    
    printf("\n========== Orders Received ==========\n");
    while(temp != NULL) {
        // strcmp() - Compares artist emails, returns 0 if match
        if(strcmp(temp->artistEmail, artistEmail) == 0) {
            printf("\nOrder ID: %d\n", temp->orderID);
            printf("Artwork: %s (ID: %d)\n", temp->artworkTitle, temp->artworkID);
            printf("Customer: %s\n", temp->customerEmail);
            printf("Quantity: %d\n", temp->quantity);
            printf("Total Price: $%.2f\n", temp->totalPrice);
            printf("-----------------------------------\n");
            found = 1;
        }
        temp = temp->next;
    }
    
    if(!found) {
        printf("\nNo orders received yet.\n");
    }
}

// Artist Menu after login
void artistMenu(char email[]) {
    int choice;
    
    while(1) {
        printf("\n========================================\n");
        printf("       Artist Dashboard\n");
        printf("========================================\n");
        printf("1. Add Artwork\n");
        printf("2. View My Artworks\n");
        printf("3. Delete My Artwork\n");
        printf("4. View All Artworks\n");
        printf("5. Search Artwork\n");
        printf("6. Sort Artworks by Price\n");
        printf("7. View Received Orders\n");
        printf("8. Logout\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                addArtwork(email);
                break;
            case 2:
                displayMyArtworks(email);
                break;
            case 3:
                deleteArtwork(email);
                break;
            case 4:
                displayAllArtworks();
                break;
            case 5:
                searchArtwork();
                break;
            case 6:
                sortArtworksByPrice();
                break;
            case 7:
                viewReceivedOrders(email);
                break;
            case 8:
                printf("\nLogged out successfully!\n");
                return;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
}

// Customer Menu after login
void customerMenu(char email[]) {
    int choice;
    
    while(1) {
        printf("\n========================================\n");
        printf("       Customer Dashboard\n");
        printf("========================================\n");
        printf("1. View All Artworks\n");
        printf("2. Search Artwork\n");
        printf("3. Sort Artworks by Price\n");
        printf("4. Place Order (Buy Artwork)\n");
        printf("5. View My Orders\n");
        printf("6. Logout\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                displayAllArtworks();
                break;
            case 2:
                searchArtwork();
                break;
            case 3:
                sortArtworksByPrice();
                break;
            case 4:
                placeOrder(email);
                break;
            case 5:
                viewMyOrders(email);
                break;
            case 6:
                printf("\nLogged out successfully!\n");
                return;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
}

// Function to login Artist
void loginArtist() {
    char email[50];
    char password[50];
    
    printf("\n=== Artist Login ===\n");
    printf("Enter Email: ");
    scanf("%s", email);
    printf("Enter Password: ");
    scanf("%s", password);
    
    struct ArtistNode* temp = artistHead;
    while(temp != NULL) {
        // strcmp() - Compares email and password, returns 0 if both match
        if(strcmp(temp->email, email) == 0 && strcmp(temp->password, password) == 0) {
            printf("\n✓ Login successful! Welcome %s\n", temp->name);
            artistMenu(email);
            return;
        }
        temp = temp->next;
    }
    
    printf("\n✗ Login failed! Invalid email or password.\n");
}

// Function to login Customer
void loginCustomer() {
    char email[50];
    char password[50];
    
    printf("\n=== Customer Login ===\n");
    printf("Enter Email: ");
    scanf("%s", email);
    printf("Enter Password: ");
    scanf("%s", password);
    
    struct CustomerNode* temp = customerHead;
    while(temp != NULL) {
        // strcmp() - Compares email and password, returns 0 if both match
        if(strcmp(temp->email, email) == 0 && strcmp(temp->password, password) == 0) {
            printf("\n✓ Login successful! Welcome %s\n", temp->name);
            customerMenu(email);
            return;
        }
        temp = temp->next;
    }
    
    printf("\n✗ Login failed! Invalid email or password.\n");
}

// Function to display all Artists
void displayArtists() {
    struct ArtistNode* temp = artistHead;
    
    if(temp == NULL) {
        printf("\nNo artists registered yet.\n");
        return;
    }
    
    printf("\n=== List of Artists ===\n");
    int count = 1;
    while(temp != NULL) {
        printf("%d. Name: %s, Email: %s, Phone: %s\n", 
               count++, temp->name, temp->email, temp->phone);
        temp = temp->next;
    }
}

// Function to display all Customers
void displayCustomers() {
    struct CustomerNode* temp = customerHead;
    
    if(temp == NULL) {
        printf("\nNo customers registered yet.\n");
        return;
    }
    
    printf("\n=== List of Customers ===\n");
    int count = 1;
    while(temp != NULL) {
        printf("%d. Name: %s, Email: %s, Phone: %s\n", 
               count++, temp->name, temp->email, temp->phone);
        temp = temp->next;
    }
}

// Function to delete Artist by email
void deleteArtist() {
    char email[50];
    printf("\nEnter Artist Email to Delete: ");
    scanf("%s", email);
    
    struct ArtistNode* temp = artistHead;
    struct ArtistNode* prev = NULL;
    
    while(temp != NULL) {
        // strcmp() - Finds artist by comparing email strings
        if(strcmp(temp->email, email) == 0) {
            if(prev == NULL) {
                artistHead = temp->next;
            } else {
                prev->next = temp->next;
            }
            // free() - Releases allocated memory for deleted artist
            free(temp);
            printf("\n✓ Artist deleted successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    
    printf("\n✗ Artist not found!\n");
}

// Function to delete Customer by email
void deleteCustomer() {
    char email[50];
    printf("\nEnter Customer Email to Delete: ");
    scanf("%s", email);
    
    struct CustomerNode* temp = customerHead;
    struct CustomerNode* prev = NULL;
    
    while(temp != NULL) {
        // strcmp() - Finds customer by comparing email strings
        if(strcmp(temp->email, email) == 0) {
            if(prev == NULL) {
                customerHead = temp->next;
            } else {
                prev->next = temp->next;
            }
            // free() - Releases allocated memory for deleted customer
            free(temp);
            printf("\n✓ Customer deleted successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    
    printf("\n✗ Customer not found!\n");
}

// Main menu
void mainMenu() {
    int choice;
    
    while(1) {
        printf("\n========================================\n");
        printf("   Welcome to ZanArt E-Commerce\n");
        printf("========================================\n");
        printf("1. Login\n");
        printf("2. Signup\n");
        printf("3. Display All Artists\n");
        printf("4. Display All Customers\n");
        printf("5. Delete Artist\n");
        printf("6. Delete Customer\n");
        printf("7. Exit\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: {
                int userType;
                printf("\nLogin as:\n");
                printf("1. Artist\n");
                printf("2. Customer\n");
                printf("Enter choice: ");
                scanf("%d", &userType);
                
                if(userType == 1) {
                    loginArtist();
                } else if(userType == 2) {
                    loginCustomer();
                } else {
                    printf("\n✗ Invalid choice!\n");
                }
                break;
            }
            case 2: {
                int userType;
                printf("\nSignup as:\n");
                printf("1. Artist\n");
                printf("2. Customer\n");
                printf("Enter choice: ");
                scanf("%d", &userType);
                
                if(userType == 1) {
                    signupArtist();
                } else if(userType == 2) {
                    signupCustomer();
                } else {
                    printf("\n✗ Invalid choice!\n");
                }
                break;
            }
            case 3:
                displayArtists();
                break;
            case 4:
                displayCustomers();
                break;
            case 5:
                deleteArtist();
                break;
            case 6:
                deleteCustomer();
                break;
            case 7:
                printf("\nThank you for using ZanArt E-Commerce!\n");
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
}

int main() {
    mainMenu();
    return 0;
}