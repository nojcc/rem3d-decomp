import { reactRouter } from "@react-router/dev/vite";
import tailwindcss from "@tailwindcss/vite";
import { defineConfig } from "vite";

export default defineConfig({
  base: "/rem3d-decomp/",
  plugins: [tailwindcss(), reactRouter()],
});
