
 int main(){

    int arr[10];
    int largest = arr[0];
    int smallest = arr[0];

    // Find largest and smallest
    for(int i = 1; i < 10; i++) {
        if(arr[i] > largest) {
            largest = arr[i];
        }

        if(arr[i] < smallest) {
            smallest = arr[i];
        }
    }
 }