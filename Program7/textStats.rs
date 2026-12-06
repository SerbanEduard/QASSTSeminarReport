// text_stats.rs
// Usage: text_stats TEXT
// TEXT is one argument (use quotes for text with spaces).

use std::env;
use std::process;

/// Counts the words in the text. Words are separated by whitespace.
fn count_words(text: &str) -> usize {
    text.split_whitespace().count()
}

/// Returns the longest word, or an empty string if there are no words.
/// If several words are equally long, the first one wins.
fn longest_word(text: &str) -> &str {
    let mut best = "";
    for word in text.split_whitespace() {
        if word.chars().count() > best.chars().count() {
            best = word;
        }
    }
    best
}

/// True if the text reads the same forwards and backwards, looking only
/// at letters and digits and ignoring upper or lower case.
fn is_palindrome(text: &str) -> bool {
    let cleaned: Vec<char> = text
        .chars()
        .filter(|c| c.is_alphanumeric())
        .map(|c| c.to_ascii_lowercase())
        .collect();
    let reversed: Vec<char> = cleaned.iter().rev().cloned().collect();
    cleaned == reversed
}

fn main() {
    let args: Vec<String> = env::args_os()
        .map(|a| a.to_string_lossy().into_owned())
        .collect();

    if args.len() != 2 {
        let program = args.first().map(String::as_str).unwrap_or("text_stats");
        println!("Usage: {} TEXT", program);
        process::exit(2);
    }

    let text = &args[1];
    println!("words: {}", count_words(text));
    println!("longest: {}", longest_word(text));
    println!(
        "palindrome: {}",
        if is_palindrome(text) { "yes" } else { "no" }
    );
}