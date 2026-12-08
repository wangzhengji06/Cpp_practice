{
  description = "C/C++ development environment with GCC and Qt";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs = { nixpkgs, ... }:
    let
      lib = nixpkgs.lib;
      forAllSystems = lib.genAttrs [
        "x86_64-linux"
        "aarch64-linux"
      ];
    in
    {
      devShells = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in
        {
          default = pkgs.mkShell {
            nativeBuildInputs = with pkgs; [
              # Formatting, LSP and static analysis
              clang-tools

              # Debugging
              gdb

              # Build tools
              cmake
              ninja
              gnumake
              pkg-config
              bear

              # Binary inspection
              binutils

              # Qt
              qt6.wrapQtAppsHook
            ];

            buildInputs = with pkgs; [
              qt6.qtbase
              qt6.qttools
            ];

            shellHook = ''
              export CC="${pkgs.stdenv.cc}/bin/gcc"
              export CXX="${pkgs.stdenv.cc}/bin/g++"

              export CLANGD_FLAGS="--query-driver=$CC,$CXX"
              export CMAKE_EXPORT_COMPILE_COMMANDS=ON

              echo "C/C++ development shell loaded"
              echo "CC  = $CC"
              echo "CXX = $CXX"
              echo ""

              gcc --version | head -n 1
              g++ --version | head -n 1
              clangd --version | head -n 1
              clang-format --version
              gdb --version | head -n 1
            '';
          };
        });
    };
}
