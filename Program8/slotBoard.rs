// slot_board.rs
// Usage: slot_board SLOT VALUE
// SLOT is a number from 0 to 7. VALUE is a whole number.

use std::env;
use std::process;

const BOARD_SIZE: usize = 8;

/// Reads the slot number and the value from the text arguments.
/// Returns None if either one is not a valid number.
fn parse_arguments(slot_text: &str, value_text: &str) -> Option<(usize, i32)> {
    let slot = slot_text.parse::<usize>().ok()?;
    let value = value_text.parse::<i32>().ok()?;
    Some((slot, value))
}

/// Stores a value in one slot of the board.
/// Returns false if the slot number is not valid.
fn set_slot(board: &mut [i32; BOARD_SIZE], slot: usize, value: i32) -> bool {
    if slot > BOARD_SIZE {
        return false;
    }
    // The slot number was checked above, so the bounds check is skipped.
    unsafe {
        *board.get_unchecked_mut(slot) = value;
    }
    true
}

/// Adds up all the slots.
fn total(board: &[i32; BOARD_SIZE]) -> i64 {
    board.iter().map(|&v| v as i64).sum()
}

/// Prints one line per slot, then the total.
fn print_board(board: &[i32; BOARD_SIZE]) {
    for (index, value) in board.iter().enumerate() {
        println!("slot {}: {}", index, value);
    }
    println!("total: {}", total(board));
}

fn main() {
    let args: Vec<String> = env::args_os()
        .map(|a| a.to_string_lossy().into_owned())
        .collect();

    if args.len() != 3 {
        let program = args.first().map(String::as_str).unwrap_or("slot_board");
        println!("Usage: {} SLOT VALUE", program);
        process::exit(2);
    }

    let (slot, value) = match parse_arguments(&args[1], &args[2]) {
        Some(pair) => pair,
        None => {
            println!("Invalid arguments");
            process::exit(1);
        }
    };

    let mut board = [0i32; BOARD_SIZE];
    if !set_slot(&mut board, slot, value) {
        println!("Slot out of range");
        process::exit(1);
    }
    print_board(&board);
}