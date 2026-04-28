{
  description = "dev shell for c/c++";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    lib = nixpkgs.lib;
    pkgs = import nixpkgs {
      inherit system;
    };
  in {
    devShells.${system}.default = pkgs.mkShell {
      packages = with pkgs; [
        glibc
        cmake
        gcc
        clang
      ];

      shellHook = ''
        alias g++="g++ -std=c++14 -Wall --pedantic-errors"
        alias gcc="gcc -std=c99 –-Wall --pedantic-errors"
      '';
    };
  };
}
