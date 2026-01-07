{
  description = "A Nix-flake-based C development environment";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs = { self, nixpkgs, ...}:
  let
    system = "x86_64-linux";
  in {
    devShells."${system}".default =
    let
      pkgs = import nixpkgs { inherit system; };
    in pkgs.mkShell.override { stdenv = pkgs.llvmPackages_latest.stdenv; }
    {
      nativeBuildInputs = with pkgs; [
        llvmPackages_latest.clang-tools
      ];

      buildInputs = with pkgs; [
        valgrind
        meson
        cmake
        ninja
        zsh
      ];

      shellHook = ''
        exec zsh
      '';

      PKG_CONFIG_ALL_STATIC = "1";
    };
  };
}
