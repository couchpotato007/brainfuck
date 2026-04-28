{
  description = "Eine einfache Nix dev shell für Rust";

  inputs = {nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";};

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    lib = nixpkgs.lib;
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    devShells.${system}.default = pkgs.mkShell {
      name = "rust-dev-shell";

      packages = with pkgs; [
        rustc
        cargo
        clippy
        rustfmt
        rust-analyzer
        rustfmt
        just
        cargo-generate
      ];
      env.RUST_SRC_PATH = "${pkgs.rust.packages.stable.rustPlatform.rustLibSrc}";
    };
  };
}
