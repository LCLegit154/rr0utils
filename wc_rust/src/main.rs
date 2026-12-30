use getopts::Options;
use std::process::ExitCode;
use std::io;
use std::env;
use std::fs;
use std::path::Path;

struct Config {
    lines: bool,
    words: bool,
    chars: bool,
    bytes: bool,
}

impl Config {
    fn from_matches(matches: &getopts::Matches) -> Self {
        let lines = matches.opt_present("l");
        let words = matches.opt_present("w");
        let chars = matches.opt_present("m");
        let bytes = matches.opt_present("c");

        let any_set = lines || words || chars || bytes;

        Self {
            lines: lines || !any_set,
            words: words || !any_set,
            chars: chars || !any_set,
            bytes: bytes || !any_set,
        }
    }
}

fn print_usage(program: &str, opts: Options) {
    let brief = format!("Usage: {} FILE [options]", program);
    print!("{}", opts.usage(&brief));
}

fn run(filepath: impl AsRef<Path>, config: &Config) -> io::Result<()> {
    let path = filepath.as_ref();
    let bytes = fs::read(path).unwrap_or_else(|err| {
        panic!("Failed to read file '{}': {}", path.display(), err);
    });
        
    let contents = String::from_utf8_lossy(&bytes);

    println!("{}", path.display());
    if config.bytes {
        println!("bytes: {}", bytes.len());
    }
    if config.chars {
        println!("chars: {}", contents.chars().count());
    }
    if config.lines {
        println!("lines: {}", contents.lines().count());
    }
    if config.words {
        println!("words: {}", contents.split_whitespace().count());
    }
    println!();
    Ok(())
}

fn main() -> ExitCode {
    let args: Vec<String> = env::args().collect();
    let program = args[0].clone();

    let mut opts = Options::new();
    opts.optflag("h", "help", "print this help menu (made by haxkcs <3)");
    opts.optflag("l", "lines", "print newline counts");
    opts.optflag("w", "words", "print word counts (whitespace delimeter)");
    opts.optflag("m", "chars", "print the character count");
    opts.optflag("c", "bytes", "prints the byte count");
    let matches = match opts.parse(&args[1..]) {
        Ok(m) => m,
        Err(e) => {
            panic!("{}", e.to_string());
        }
    };

    if matches.opt_present("h") {
        print_usage(&program, opts);
        return ExitCode::SUCCESS;
    }

    let config = Config::from_matches(&matches);

    for arg in &matches.free {
        let _ = run(&arg, &config);
    }

    ExitCode::SUCCESS
}

