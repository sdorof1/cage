{ pkgs ? import <nixpkgs> { } }:


let
  # Создаём оверлей, который переопределяет wlroots_0_20
  wlrootsOverlay = final: prev: {
    wlroots_0_20 = prev.wlroots_0_20.overrideAttrs (oldAttrs: rec {
      version = "0.20.2";
      src = prev.fetchFromGitLab {
        domain = "gitlab.freedesktop.org";
        owner = "wlroots";
        repo = "wlroots";
        rev = version;
        # Хэш нужно будет обновить, см. примечание ниже
        hash = "sha256-VdYymvzYp6/R255AK20j4xTd+JbCZgNiRfgeRJD+UZY=";
      };
    });
  };

  # Применяем оверлей к нашему набору пакетов
  pkgsWithOverlay = import <nixpkgs> { overlays = [ wlrootsOverlay ]; };

in
pkgsWithOverlay.mkShell {
  buildInputs = with pkgsWithOverlay; [
    # Инструменты сборки
    cmake
    meson
    ninja
    pkg-config
    scdoc

    # Библиотеки (в Nix они сразу содержат заголовки для разработки)
    wlroots_0_20
    wayland
    wayland-protocols
    libxkbcommon
    pixman
    libdrm
    libxcb
    xcbutilwm
    libpng
  ];

  # Иногда для сборки нужны переменные окружения (опционально)
  # shellHook = ''
  #   echo "Среда разработки готова"
  # '';
}
