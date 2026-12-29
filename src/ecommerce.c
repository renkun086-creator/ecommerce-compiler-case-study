#include <stdio.h>

#define MAX_ITEMS 100

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/*
 * Reads an integer safely from stdin.
 * Returns 1 on success, 0 on invalid non-numeric input, and -1 on EOF.
 */
static int read_int(const char *prompt, int *out) {
    int result;
    printf("%s", prompt);
    result = scanf("%d", out);
    if (result == EOF) {
        return -1;
    }
    if (result != 1) {
        clear_input_buffer();
        return 0;
    }
    return 1;
}

int main(void) {
    int product[MAX_ITEMS];
    int customer[MAX_ITEMS];
    int ordered[MAX_ITEMS] = {0};
    int p = 0, c = 0;
    int choice, pid, cid, discount;

    while (1) {
        printf("\n--- E-COMMERCE MANAGEMENT ---");
        printf("\n1. Add Product");
        printf("\n2. Register Customer");
        printf("\n3. Place Order");
        printf("\n4. Cancel Order");
        printf("\n5. Apply Discount");
        printf("\n6. Exit\n");

        int status = read_int("Enter choice: ", &choice);
        if (status == -1) {
            printf("\nEnd of input reached. Exiting.\n");
            return 0;
        }
        if (status == 0) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1: {
                int i, duplicate = 0;
                if (p >= MAX_ITEMS) {
                    printf("Product list is full (max %d).\n", MAX_ITEMS);
                    break;
                }
                status = read_int("Enter Product ID: ", &pid);
                if (status != 1) {
                    printf("Invalid Product ID!\n");
                    if (status == -1) return 0;
                    break;
                }
                for (i = 0; i < p; i++) {
                    if (product[i] == pid) {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate) {
                    printf("Product ID already exists!\n");
                    break;
                }
                product[p] = pid;
                ordered[p] = 0;
                p++;
                printf("Product added successfully!\n");
                break;
            }

            case 2: {
                int j, duplicate = 0;
                if (c >= MAX_ITEMS) {
                    printf("Customer list is full (max %d).\n", MAX_ITEMS);
                    break;
                }
                status = read_int("Enter Customer ID: ", &cid);
                if (status != 1) {
                    printf("Invalid Customer ID!\n");
                    if (status == -1) return 0;
                    break;
                }
                for (j = 0; j < c; j++) {
                    if (customer[j] == cid) {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate) {
                    printf("Customer ID already exists!\n");
                    break;
                }
                customer[c] = cid;
                c++;
                printf("Customer registered!\n");
                break;
            }

            case 3: {
                int i, j;
                int foundProduct = 0;
                int foundCustomer = 0;
                int productIndex = -1;

                status = read_int("Enter Product ID: ", &pid);
                if (status != 1) {
                    printf("Invalid Product ID!\n");
                    if (status == -1) return 0;
                    break;
                }
                status = read_int("Enter Customer ID: ", &cid);
                if (status != 1) {
                    printf("Invalid Customer ID!\n");
                    if (status == -1) return 0;
                    break;
                }

                for (i = 0; i < p; i++) {
                    if (product[i] == pid) {
                        foundProduct = 1;
                        productIndex = i;
                        break;
                    }
                }
                for (j = 0; j < c; j++) {
                    if (customer[j] == cid) {
                        foundCustomer = 1;
                        break;
                    }
                }

                /* Short-circuit evaluation prevents indexing ordered[-1] */
                if (foundProduct && foundCustomer && !ordered[productIndex]) {
                    ordered[productIndex] = 1;
                    printf("Order placed successfully!\n");
                } else {
                    printf("Invalid ID or product unavailable!\n");
                }
                break;
            }

            case 4: {
                int i, found = 0;

                status = read_int("Enter Product ID to cancel: ", &pid);
                if (status != 1) {
                    printf("Invalid Product ID!\n");
                    if (status == -1) return 0;
                    break;
                }

                for (i = 0; i < p; i++) {
                    if (product[i] == pid && ordered[i]) {
                        ordered[i] = 0;
                        found = 1;
                        break;
                    }
                }

                if (found) {
                    printf("Order cancelled successfully!\n");
                } else {
                    printf("Order not found!\n");
                }
                break;
            }

            case 5: {
                status = read_int("Enter discount amount: ", &discount);
                if (status != 1) {
                    printf("Invalid discount amount!\n");
                    if (status == -1) return 0;
                    break;
                }

                if (discount >= 0) {
                    printf("Discount = Rs.%d\n", discount);
                } else {
                    printf("Invalid discount amount!\n");
                }
                break;
            }

            case 6:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
                break;
        }
    }
}
