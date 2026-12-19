{
  description = "Development Environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  };

  outputs =
    { self, nixpkgs }:
    let
      perPlatform = nixpkgs.lib.genAttrs [
        "aarch64-linux"
        "aarch64-darwin"
      ];
    in
    {
      devShells = perPlatform (
        sys:
        let
          pkgs = nixpkgs.legacyPackages.${sys};
        in
        {
          default = pkgs.mkShell {
            packages = [
              pkgs.pre-commit
              pkgs.pkg-config
              pkgs.sdl3
              pkgs.python3
              pkgs.ninja
              pkgs.meson
              pkgs.clang-tools
            ];
          };
        }
      );
    };
}
