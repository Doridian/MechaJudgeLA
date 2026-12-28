// The page's globals that web_check.mts's page.evaluate and addInitScript
// callbacks use (they run in the page): its scripts' (port/web/*.ts) and
// what web_check.mts adds itself.

declare var Module: MechaModule;
declare var HEAPU8: Uint8Array;
declare const statusEl: HTMLElement;
declare let started: boolean;
declare const ORIGINAL: Record<string, string>;
declare function loaded<T>(f: T | undefined, name: string): T;
declare function val(id: string): string;
declare function setVal(id: string, v: string): void;
declare function keepVal(id: string): void;
declare function keyArgs(): string[];
declare const acts: Record<string, string[]>; /* (keys.ts) */
declare function greyOut(): void;
declare function preset(p: Record<string, string>): void;

interface Window {
  __plug(): void;                              /* the test pad connected */
  __press(button: number, on: boolean): void;  /* and its buttons */
  __away(on: boolean): void;                   /* the page hidden, and back */
  __load: number;                              /* the ms lost in each animation frame */
  __context(): void;                           /* WebGL's memory given back */
}
