use std::{
    env,
    io::{self, Write, stdout},
};

fn main() {
    let args: Vec<String> = env::args().collect();
    let mut stdout = io::stdout();

    let program = std::fs::read(&args[1]).unwrap();
    let cell_count = 30000;
    let mut cells = vec![0u8; cell_count];

    let mut pc: usize = 0;
    let mut ptr: usize = 0;

    while pc < program.len() {
        match program[pc] {
            b'>' => ptr += 1,
            b'<' => ptr -= 1,
            b'+' => {
                if ptr > cell_count {
                    eprintln!("Memory overflow");
                }
                cells[ptr] = cells[ptr].wrapping_add(1);
            }
            b'-' => {
                cells[ptr] = cells[ptr].wrapping_sub(1);
            }
            b',' => {}
            b'.' => stdout.write_all(&[cells[ptr]]).unwrap(),
            b'[' => {
                if cells[ptr] == 0 {
                    let mut counter = 0;
                    loop {
                        pc += 1;
                        if program[pc] == b'[' {
                            counter += 1;
                        } else if program[pc] == b']' {
                            if counter == 0 {
                                break;
                            }
                            counter -= 1;
                        }
                    }
                }
            }
            b']' => {
                if cells[ptr] != 0 {
                    let mut counter = 0;
                    loop {
                        pc -= 1;
                        if program[pc] == b']' {
                            counter += 1;
                        } else if program[pc] == b'[' {
                            if counter == 0 {
                                break;
                            }
                            counter -= 1;
                        }
                    }
                }
            }
            _ => {}
        }
        pc += 1;
    }
}
