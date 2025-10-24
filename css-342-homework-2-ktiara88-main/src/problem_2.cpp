#include "problem_2.h"
#include <iostream>

template<class T>
void ArrayList<T>::push_front(const T &value) {
    if (num_of_element < max_capacity) { // ensure that we aren't going over the capacity
        // for loop which shifts every element to the right, so that we can insert a new value in the front
        for (int i = num_of_element - 1; i >= 0; i--) {
            *(data + i + 1) = *(data + i);
        }
        *(data) = value; // assign the 0th index to the value
        num_of_element++; // update num of elements
    }
}

template<class T>
void ArrayList<T>::push_back(const T &value) {
    if (num_of_element < max_capacity) { // ensure that we aren't going over the capacity
        *(data + num_of_element) = value; // assign the next open index to the value
        num_of_element++; // update num of elements
    }
}

template<class T>
void ArrayList<T>::pop_back() {
    if (num_of_element > 0) { // ensures we have at least one element
        num_of_element--; // decrement the num of elements
    }
    // there is no need to actually remove the last element since we can just override it when pushing back
}

template<class T>
void ArrayList<T>::pop_front() {
    if (num_of_element > 0) { // ensure that we have at least one element
        shift_left_to(0); // shift every element to the left, which will get rid of the 0th element
        num_of_element--; // decrement num of elements
    }
}

template<class T>
void ArrayList<T>::remove(T &val) {
    int index = 0; // create an int that will keep track of where we are in the list
    while (index < num_of_element) { // run until we reach the end of the list
        if (*(data + index) == val) { // if the element at the index is equal to the value
            shift_left_to(index); // shift left to the index
            num_of_element--; // decrement num of element
        } else {
            index++; // otherwise, increment the index
        }
    }
}

template<class T>
void ArrayList<T>::merge(const List<T> &ot) {
    auto &other_list = (ArrayList<T> &)ot; // type cast the List ot to be an ArrayList

    // ensure that we have enough capacity; if we don't, then create enough capacity for the num_of_element in both lists
    if (num_of_element + other_list.num_of_element > max_capacity) {
        int new_max_capacity = num_of_element + other_list.num_of_element; // create a new max capacity variable
        T *temp = new T[new_max_capacity]; // create a temporary array with the new max capacity

        // iterate through the original array list and fill the temporary array with its values
        for (int i = 0; i < num_of_element; i++) {
            *(temp + i)= *(data + i);
        }

        delete [] data; // delete the old data
        data = temp; // set data to temp
        max_capacity = new_max_capacity; // update max capacity to the new max capacity
    }

    int index1 = 0, index2 = 0; // create two variables to keep track of where we are in each list

    // run this loop, only while we have elements to go through in BOTH lists
    while (index1 < num_of_element && index2 < other_list.num_of_element) {
        if (*(data + index1) <= *(other_list.data + index2)) {
            // if a given element in list1's index is less than or equal to a given element in list2's index, increment
            // simply index1, since the element is already in the right spot
            index1++;
        } else {
            // otherwise, shift elements to the right, from index1
            for (int i = num_of_element - 1; i >= index1; i--) {
                *(data + i + 1) = *(data + i);
            }
            // after shifting, insert in list2's given element into list1 using a reference
            T &ref = *(other_list.data + index2);
            *(data + index1) = ref;
            num_of_element++;
            index2++;
        }
    }
    // after going through all the elements, there may be some elements from the list2 that have not yet been merged,
    // so create a while loop that will iterate through the rest of list2 and push it to the back of list1 using a reference
    while (index2 < other_list.num_of_element) {
        T &ref = *(other_list.data + index2);
        push_back (ref);
        index2++;
    }
}