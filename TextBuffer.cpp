#include <list>
#include <string>
#include <iostream> // debug
#include "List.hpp"
#include "TextBuffer.hpp"
using namespace std;  // debug

//-------------------------------------------------------delete anything over this--90!-
// TextBuffer.cpp, for function prototypes in TextBuffer.hpp
// Not sure if main is needed
/*  datum is a LONG linked list, there's no "rows", only 1 row
    Cursor moves freely on 1 line. Row and Column will show the displayed position
    of the fin 
    "Pass the end" point, is the last last of the linked list, not \n*/ 

// TextBuffer class

  //EFFECTS: Creates an empty text buffer. Its cursor is at the past-the-end
  //         position, with row 1, column 0, and index 0.
TextBuffer::TextBuffer(){
    // defualt initializer
    row = 1;
    column = 0;
    index = 0;
    cursor = data.end();
    // row is the displaced row (start with 1)
    // column is the displaced column 
    // index is the true position of the cursor in the linked list (set to nulltpr)
}

//MODIFIES: *this
  //EFFECTS:  Moves the cursor one position forward and returns true,
  //          unless the cursor is already at the past-the-end position,
  //          in which case this does nothing and returns false.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
bool TextBuffer::forward(){
    // if cursor is NOT at the end of the line
    if (cursor == data.end()){
      return false;
    }
    if (!is_at_end() && *cursor != '\n'){
        column++;   // display move by 1 
        index++;    // true pos move by 1
        cursor++;     // move cursor 1 over?
        return true;
    } else if(*cursor == '\n'){
      cursor++;
      row++;
      index++;
      column = 0;
      return true;
    }else{
        return false;
    }
    
}

//MODIFIES: *this
  //EFFECTS:  Moves the cursor one position backward and returns true,
  //          unless the cursor is already at the first character in
  //          the buffer, in which case this does nothing and returns false.
  //HINT:     Implement and use the private compute_column() member
  //          function to compute the column when moving left from the
  //          beginning of a line to the end of the previous one.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
bool TextBuffer::backward(){
    // if not at the 1st char (column 0)
    //cout<<"got here"<<endl;
    if(cursor == data.begin()){
      return false;
    }

    if (cursor != data.begin()){
      cursor--;
      index--;
          if(*cursor == '\n'){

          row--;
          column = compute_column();
          } else {
          column--;
          }
        return true;
        }

      return false;
  }

  //MODIFIES: *this
  //EFFECTS:  Inserts a character in the buffer before the cursor position.
  //          If the cursor is at the past-the-end position, this means the
  //          inserted character is the last character in the buffer.
  //          The cursor remains in the same place as before the insertion.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
void TextBuffer::insert(char c){
    // cursor at end
        // add character
        // cursor remains at same place? at end?
        // don't care where the cursor is at, could be at anywhere
        // just fucking jam it in
        // however do care about what is being passed into
      data.insert(cursor, c);
      if(c != '\n'){
        column++;
        index++;
      } else {
        // still jam it in, but change row
        row++;
        column = 0;
        index++;
      }
    //cout<<"got here"<<endl;
}

  //MODIFIES: *this
  //EFFECTS:  Removes the character from the buffer that is at the cursor and
  //          returns true, unless the cursor is at the past-the-end position,
  //          in which case this does nothing and returns false.
  //          The cursor will now point to the character that was after the
  //          deleted character, or the past-the-end position if the deleted
  //          character was the last one in the buffer.
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
bool TextBuffer::remove(){
    // if at past the end
    if(cursor == data.end()){
      return false;
    }

    cursor = data.erase(cursor);

    
    return true;
  }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the start of the current row (column 0).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
  void TextBuffer::move_to_row_start(){
    //move cursor to row start
    // how do I move a cursor? 
    // there are many rows in 1 line, move column times (to 1 over \n)
        // if to just \n move column+1 times
    while (column != 0){
        column--;
        cursor--;
        index--;
    }
    // this only goes to the very beginning of the list
    //cursor = this->data.begin();    
    
    // move column to 0

  }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the end of the current row (the
  //          newline character that ends the row, or the past-the-end
  //          position if the row is the last one in the buffer).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
void TextBuffer::move_to_row_end(){
    // move to end of row, move until sees \n
    // found \n or node is empty
    while(cursor != data.end() && *cursor != '\n'){
        forward();
    }
}

  //REQUIRES: new_column >= 0
  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the given column in the current row,
  //          if it exists. If the row does not have that many columns,
  //          moves to the end of the row (the newline character that
  //          ends the row, or the past-the-end position if the row is
  //          the last one in the buffer).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
void TextBuffer::move_to_column(int new_column){
    // keep going until reaches end of line, or arrives at the required value
    assert(new_column >= 0);
    //int counter = column;
    move_to_row_start();

    for (int i = 0; i < new_column && cursor != data.end()&& *cursor != '\n'; i++){
      forward();
    }
    }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the previous row, retaining the
  //          current column if possible. If the previous row is
  //          shorter than the current column, moves to the end of the
  //          previous row (the newline character that ends the row).
  //          Does nothing if the cursor is already in the first row.
  //          Returns true if the position changed, or false if it did
  //          not (i.e. if the cursor was already in the first row).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
bool TextBuffer::up(){
  // see if at 1st row
  int colcurrent = column;
    if(row == 1){
      return false;
    }

    move_to_row_start(); // move to start of current row
    backward(); // Move to the newline of the previous row

    move_to_column(colcurrent);
    return true;
  }

  //MODIFIES: *this
  //EFFECTS:  Moves the cursor to the next row, retaining the current
  //          column if possible. If the next row is shorter than the
  //          current column, moves to the end of the next row (the
  //          newline character that ends the row, or the past-the-end
  //          position if the row is the last one in the buffer). Does
  //          nothing if the cursor is already in the last row.
  //          Returns true if the position changed, or false if it did
  //          not (i.e. if the cursor was already in the last row).
  //NOTE:     Your implementation must update the row, column, and index
  //          if appropriate to maintain all invariants.
bool TextBuffer::down(){
  // save column data
  int colcurrent = column;
  //Iterator temp = cursor;
  //int counter = 0;
  //bool is_last_row = false;
  
    if (is_at_end()) {
        return false;
    }

    move_to_row_end();  

    if (is_at_end()) {
        return false;  
    }
    
    if (cursor == data.end()) {
      move_to_row_start();
      move_to_column(colcurrent);
      return false;
    }
    forward();
    move_to_column(colcurrent);
    return true;
}

  //EFFECTS:  Returns whether the cursor is at the past-the-end position.
bool TextBuffer::is_at_end() const{
    return cursor == data.end();
}

  //REQUIRES: the cursor is not at the past-the-end position
  //EFFECTS:  Returns the character at the current cursor
char TextBuffer::data_at_cursor() const{
    if(cursor != data.end()){
    return *(cursor);
}
    return '\n';
}


  //EFFECTS:  Returns the row of the character at the current cursor.
int TextBuffer::get_row() const{
    return row;
}

  //EFFECTS:  Returns the column of the character at the current cursor.
int TextBuffer::get_column() const{
    return column;
  }

  //EFFECTS:  Returns the index of the character at the current cursor
  //          with respect to the entire contents. If the cursor is at
  //          the past-the-end position, returns size() as the index.
int TextBuffer::get_index() const{
    if(data_at_cursor()){
        return index;
    } else {
        return size();
    }
    
}

  //EFFECTS:  Returns the number of characters in the buffer.
int TextBuffer::size() const{
    return data.size();

}

  //EFFECTS:  Returns the contents of the text buffer as a string.
  //HINT: Implement this using the string constructor that takes a
  //      begin and end iterator. You may use this implementation:
  //        return std::string(data.begin(), data.end());
  std::string TextBuffer::stringify() const{
    return std::string(data.begin(), data.end()); 
  }



  int TextBuffer::compute_column() const {
    int column = 0;
    Iterator it = cursor;  
    while (it != data.begin() && *(--it) != '\n') {
        ++column;
    }
    return column;
  }






