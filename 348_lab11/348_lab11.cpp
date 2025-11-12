/*
EECS 348 Lab 11
Modified Lab 9 Matrix Operations - Uses operation overloading, class, template
Inputs: Matrix text file
Outputs: Addition, Multiplication, Diagonal sum, 
Row and Col swap, Element updates
------------------------------------------------------------------------------
Collaborators: ACM
Author: Aaron Ammons
Date Created: 11/08/25
*/

//AUTHORED BY: Author 
#include <iostream> //input/output
#include <fstream> //read from file
#include <iomanip> //for setw formatting, control text spacing 
using namespace std; //to use cout and cin without std::

//matrix class definition
class Matrix{
private:
    int N; //NxN matrix dimension
    int** data; //allocate 2d array  

public:
    //constructor
    Matrix(int size =0) : N(size){ //init N with provided size               
        if (N > 0){ //only allocate if valid size                             
            data = new int*[N]; //allocate mem for array of int* (rows)
            for (int i = 0; i < N; i++){
                data[i] = new int[N]; //allocate each row of N ints
                for (int j = 0; j < N; j++){
                    data[i][j] = 0;//init all vals to 0
                }
            }
        } 
        else{
            //AUTHORED BY: ACM
            data = nullptr; //if size is 0, point to null
        }
    }
    //AUTHORED BY: Author with help from ACM 
    ~Matrix() {
        if (data != nullptr) { //only free mem when allocated
            for (int i = 0; i < N; i++){
                delete[] data[i]; // delete rows
            }
            delete[] data; //delete row ptr arr
        }
    }

    //copy constructor
    Matrix(const Matrix& other) : N(other.N) {
        data = new int*[N]; //allocate new mem for cpy
        for (int i = 0; i < N; i++){
            data[i] = new int[N];//allocate row
            for (int j=0; j <N; j++){
                data[i][j] = other.data[i][j];//cpy val from other matrix
            }
        }
    }
    //assignment operator
    Matrix& operator=(const Matrix& other) {
        if (this == &other) {
            return *this;//prevent self-assignment
        }

        //free existing mem first
        for (int i = 0; i < N; i++){
            delete[] data[i];
        }
        delete[] data;

        //copy new size
        N = other.N;
        data = new int*[N]; // allocate mem for new size
        for(int i = 0; i < N; i++) {
            data[i] = new int[N];
            for(int j= 0; j < N; j++)
                data[i][j] = other.data[i][j];//copy over data
        }
        return *this;

    }

    //AUTHORED BY: Author
    //load matrix from file
    //return true for success
    //return false if file contains too little nums 
    bool read_file(ifstream& file){
        for(int i = 0; i < N; i++){//loop row
            for (int j = 0; j< N; j++) { // loop col
                if (!(file >> data[i][j])) { //read int, fails if not int or missing
                    cout << "Not enough valid numbers in file."
                         << N << "x" << N << " matrix.\n";
                    return false; //stop read
                }
            }
        }

        return true;//successful read
    }

    //print aligned matrix 
    void print() const{
        for(int i = 0; i < N; i++) {//loop row
            for (int j = 0; j < N; j++) //loop col          
                cout << setw(4) << data[i][j];//print val in width of 4
            cout << endl; //next line after row
        }
    }

    //AUTHORED BY: Author with help from ACM
    //overload +operator 
    Matrix operator+(const Matrix& other) const {
        Matrix result(N); //result matrix of same size
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                result.data[i][j] = data[i][j] + other.data[i][j]; //element-wise add
        return result; //return new matrix
    }

   
    //AUTHORED BY: Author
    //overload *operator 
    Matrix operator*(const Matrix& other) const {
        Matrix result(N); //result matrix init to 0
        for (int i = 0; i < N; i++) //row A
            for (int j = 0; j < N; j++) //col B
                for (int k = 0; k <N; k++) //shared dimension
                    result.data[i][j] += data[i][k] * other.data[k][j]; //sum of products
        return result;//ret product
    }

    //compute and display diagonal sums
    void diagonal_sums() const{
        int main_diag = 0, sec_diag = 0; //init sums
        for(int i = 0; i < N; i++){ //iterate over diag idxs
            main_diag += data[i][i]; //top left to bottom right
            sec_diag += data[i][N - 1 - i]; //top right to bottom left
        }
        cout << "Main diagonal sum: " << main_diag << endl;
        cout << "Secondary diagonal sum: " << sec_diag << endl;
    }

 
    //swap rows and ret new matrix
    Matrix swap_rows(int row1 = 0, int row2 = 1) const {
        Matrix result(*this); //make a copy to keep original 
        if(row1 < 0 || row2 < 0 || row1 >= N || row2 >= N){
            cout << "Invalid row indices.\n"; //validate indices
            return result;
        }
        for(int j = 0; j < N; j++){ //loop cols
            swap(result.data[row1][j], result.data[row2][j]); //swap elements
        }
        return result;
    }
    //swap columns and return 
    Matrix swap_cols(int col1 = 0, int col2 = 1) const {
        Matrix result(*this); //make copy to keep original 
        if (col1 < 0 || col2 < 0 || col1 >= N || col2 >= N) {
            cout << "Invalid column indices.\n"; //validate indices
            return result;
        }
        for (int i = 0; i < N; i++) //loop rows               
            swap(result.data[i][col1], result.data[i][col2]); //swap elements in rows
        return result;
    }
    //update element at (1,1) and return 
    Matrix update(int row = 0, int col = 0, int value = 100) const {
        Matrix result(*this);//copy current matrix
        if (row < 0 || col < 0 || row >= N || col >= N) {
            cout << "Invalid indices.\n"; //check for out of range
            return result;
        }
        result.data[row][col] = value; //set given pos to new val
        return result;
    }
}; //end Matrix

//main 
int main(){
    string filename; //hold filename input
    cout << "Enter filename: "; //prompt user
    cin >> filename; //read filename 

    ifstream file(filename); //try opening file
    if (!file){//opening failed
        cout << "Unable to open file '" << filename << "'.\n";
        return 1; //error exit 
    }

    int N; //hold matrix dimension
    if (!(file >> N)){ //read first int
        cout << "File does not start with valid size.\n";
        return 1;
    }

    if (N <= 0){ //positive size
        cout << "Invalid matrix size\n";
        return 1;
    }

    Matrix A(N), B(N); //create two NxN matrices

    //load matrix A and B from file
    if(!A.read_file(file)){ //try read A
        cout << "Failed to load Matrix A.\n";
        return 1;
    }

    if (!B.read_file(file)){//try read B
        cout << "Failed to load Matrix B.\n";
        return 1;
    }
    file.close(); //close file after read


    //display outputs
    //print orignal matrix A
    cout << "\nMatrix A:\n";
    A.print(); 

    //print original matrix B
    cout << "\nMatrix B:\n";
    B.print(); 

    //print sum of matrices
    cout << "\n1.Add matrices (A + B):\n";
    Matrix sum = A + B;
    sum.print(); 

    //print product of matrices
    cout << "\n2.Multiply matrices (A * B):\n";
    Matrix product = A * B;
    product.print(); 

    //print diagonal sums
    cout << "\n3.Diagonal sums of A:\n";
    A.diagonal_sums();

    //print row swap
    cout << "\n4.Swap rows 0 and 1:\n";
    Matrix swappedRows = A.swap_rows();
    swappedRows.print();

    //print col swap
    cout << "\n5.Swap columns 0 and 1:\n";
    Matrix swappedCols = swappedRows.swap_cols(); //chain from swappedRows
    swappedCols.print();

    //print with element updated at (1,1)
    cout << "\n6.Update element at (1,1) to 99:\n";
    Matrix updated = swappedCols.update(1, 1, 99); //chain from swappedCols
    updated.print();

    cout << "\nProgram ending...\n";
    return 0; //successful end 
}
