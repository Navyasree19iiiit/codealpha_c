
#include <stdio.h>

// Function to input matrix
void inputMatrix(int rows, int cols, int matrix[10][10]) {
    int i, j;

    printf("Enter elements of matrix:\n");
    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
}

// Function to display matrix
void displayMatrix(int rows, int cols, int matrix[10][10]) {
    int i, j;

    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            printf("%d\t", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function for matrix addition
void addMatrix(int rows, int cols, int A[10][10], int B[10][10], int result[10][10]) {
    int i, j;

    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            result[i][j] = A[i][j] + B[i][j];
        }
    }
}

// Function for matrix multiplication
void multiplyMatrix(int r1, int c1, int r2, int c2,
                    int A[10][10], int B[10][10], int result[10][10]) {
    int i, j, k;

    for(i = 0; i < r1; i++) {
        for(j = 0; j < c2; j++) {
            result[i][j] = 0;

            for(k = 0; k < c1; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Function for transpose
void transposeMatrix(int rows, int cols, int matrix[10][10], int transpose[10][10]) {
    int i, j;

    for(i = 0; i < rows; i++) {
        for(j = 0; j < cols; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }
}

int main() {
    int A[10][10], B[10][10], result[10][10], transpose[10][10];
    int r1, c1, r2, c2, choice;

    printf("Enter rows and columns of first matrix: ");
    scanf("%d %d", &r1, &c1);

    inputMatrix(r1, c1, A);

    printf("Enter rows and columns of second matrix: ");
    scanf("%d %d", &r2, &c2);

    inputMatrix(r2, c2, B);

    printf("\nChoose Operation:\n");
    printf("1. Matrix Addition\n");
    printf("2. Matrix Multiplication\n");
    printf("3. Transpose of First Matrix\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch(choice) {

        case 1:
            if(r1 == r2 && c1 == c2) {
                addMatrix(r1, c1, A, B, result);

                printf("\nResult of Matrix Addition:\n");
                displayMatrix(r1, c1, result);
            } else {
                printf("Addition not possible! Matrix sizes must be same.\n");
            }
            break;

        case 2:
            if(c1 == r2) {
                multiplyMatrix(r1, c1, r2, c2, A, B, result);

                printf("\nResult of Matrix Multiplication:\n");
                displayMatrix(r1, c2, result);
            } else {
                printf("Multiplication not possible! Columns of first matrix must equal rows of second matrix.\n");
            }
            break;

        case 3:
            transposeMatrix(r1, c1, A, transpose);

            printf("\nTranspose of First Matrix:\n");
            displayMatrix(c1, r1, transpose);
            break;

        default:
            printf("Invalid choice!\n");
    }

    return 0;
}