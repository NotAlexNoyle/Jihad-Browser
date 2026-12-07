// Copyright 2026 NotAlexNoyle.
// Licensed under the Apache License, Version 2.0; see ../../LICENSE.
//
// Mochi (Enyo 2) UI variant of Jihad Browser — main application kind.
//
// This is the browser SHELL: a Mochi-composed toolbar (back / forward / reload /
// stop + address input + menu), a load ProgressBar, the JihadWebView content
// region, and the overflow menu + parity views. Feature parity with the Enyo 1.0 app
// (bookmarks / history / downloads / find / preferences / start page /
// alert-confirm-prompt-SSL dialogs) is provided by the T-053 views + overlay dialogs
// below. NOTE: those are plain Control OVERLAYS, not mochi.Popup — a floating/modal
// mochi.Popup crashes the card on this engine (see JihadDialogs.js / PARITY.md).
//
// Contract invariant (cavekit-ipc-contract R1, cavekit-mochi-ui R3): the UI
// drives the engine ONLY through JihadWebView's callBrowserAdapter proxy and the
// palm://net.riverstonerelay.jihadBrowserMochi/* Luna service — the identical method-name set
// and URIs the Enyo 1.0 app uses (../../app/source/Browser.js). See
// ../../docs/IPC-CONTRACT.md.
//
// Layout: FittableRows (toolbar / progress / view). The toolbar is a
// FittableColumns whose address box is `fit: true`, so the chrome reflows to the
// panel width with no hardcoded pixels beyond the shared 1024x768 both TouchPad
// models use. The toolbar is NOT wrapped in mochi.Header — Header reserves a
// title slot and pads its client, which would keep the address field from taking
// the free width. Nav glyphs are inline base64 SVG data URIs (no image assets),
// stroked white on the dark toolbar so they read against the chrome.



// Toolbar icons: crisp PNGs (this engine renders neither the mochi.IconButton
// sprites, CSS-background SVGs, nor the needed font glyphs; and border-radius:50%
// is not a circle here). A persona recolours them via CSS `filter` or swaps a URI.
enyo.JihadIcons = {
	back: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAABZklEQVR4nO3WP27CMBQG8M8kbHSBofeoxNLLdKJqL9MD9Bxdegek/jkDA8hKHGyTENvwdYHKrQStlAQJtW+zHfuXp8R+Bv6j5RBNFyDZA0AAEEKw8Rv9AovbjRM4hqUAsFgsrquqepJSXnSG7jEp5biqKkmSWut3kkOS4hjaOzRwDBNCBCnleDAYPG82m+F2uwWA1/l8XqOF/+ILBnxmlltrNyS5XC4fo2faAX/CSCZni/VOjhVFMS7LMl+tViRJY0z72B4k2c/z/CWEwLIsvbX2oQl2cFvsFiOAVAgxcs5tkySBc+5tP7f1o4xkAgB5nt+EEKi1DiEEZll2CwDT6bTfKhijSqmJ957GGO+9p1JqshtPu0DTGLXWur+DOuditLtKEX/Tuq5ZFMU9yfR7jWwdreua3ntqrQtjzOVP5akxmmXZ3Xq9nimlrnb97WcYoT0AmM1mo127uytGhIoYP0mcJLOziQ/XcMKJTkZM8wAAAABJRU5ErkJggg==",
	forward: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAABF0lEQVR4nO3WP07DMBQG8Je4IhJHYWdm4BxsbdeepyzciClnyJI/z46fHBU7fCyxqAoCocZBiH6TZUv+ObGtZ6JLfjMAcgBqMeyzdlKs67o7rfV26lslwwBkzHzvnGMAYOZ1MjTumdZ6CwDW2oP3Hsy8SYnmRERt266997DWviyBroiImHnjvYeI/F90/itzjIYQICLjYqgx5sE5J9baUURC3/c3X6FnrySE8ExEBwCvRVEopdT1uXN+SPy6uq5vh2HQIjICgNZ6X5bl1ay/9ATrImaMeZzGMwDZUpj6s1hORFRV1TJYrBbDMLQiEpJhcUKi92oxVYx9EuwIzYmImqbZWWufYl8S7BSd2vMd/e/Q5O+ZS36aN0Yfu5TQd0NKAAAAAElFTkSuQmCC",
	reload: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAADgAAAA4CAYAAACohjseAAAENklEQVR4nO3aW4hVVRzH8c9kZZImokZkWkgqRc14KaeESM0udqGL2FO+RGUQQfQeYVDZY1ER1Js9RDco0m6GYUaDmimBUIlkVJZGjVjRxbCHtQ+uOc6cvfY5e1mn/MLAWmvv/d//3/zXba//6RkcHPRf5oR/2oHcHBfYBZzT6mK3C5yG91rd0M0Cp2EDpre6qVsFJomDEzM5MBoLsAgXYhbOwFj04CC+wy5swwfYiD8T7d8uQRz1C5yHlbgV41vcN6H4Ow83FG0/4RU8jU/qcqiuLjoXb2Mr7tRa3EhMwB1CRN/E7Doc6zSCY7Aa92DUCPfswk7swa/FOycXfxdg6jDPXIMr8TgeKJ5ri04EzsJLwhhrZiPWYB2+TbCzBCvQH7WPwv3FtWXCP6oy7XbRfnzoaHFrcREux3PKxcFneAqXCJPSO03XezGA+e042o7AfqzHxKhtH27C9fi4HUcK3sfVQjQPRO0ThQW9f5hnWlJV4CwhSmOjtgHMwWtVX96C54XIbY3axuINzKhiqIrAMcKYiyP3rjBGUrpiVb4qbA9EbZMKH5LnjioCVxs65gZwM36pYKMqB3AVtkRtfVicaqAn8YN3LjY7shTsE7pljsgNx3RhfWysr4eFHVGDnqOeKEiN4KOGrnN3OXbiYDfujuojCmomReA8oZs0WKveCSWVF4RZthIpAlc21R+s+pIaeajqA2Wz0Whh49xgo87WuZjkT55OKIvgAkM3zmtqeu8xEUe5wEVN9XU1vPOYiaO8i/ZG5V3qmTmvFRbrTliAk4ry/lY3lgmcGZV3duJRxDM12UmirIueHpX35HQkF2UCx0XlgzkdyUW3nqolUyYwjtppOR3JRZnAfVF5Wk5HclEm8POofH5OR3JRJnBHVD4XZ2b0JQtlAjc01a/L5UguygR+hMGoviKfK3koE/i7oduqy3BxPnfqJ2UdbN5arcrhSC5SBG7DW1F9KW7J4079pB46zRZOthqb8/3CodM3Wbw6mim4LaofwhMS0m2p54vb8STuK+qT8SquwM+JNtrlVLwunOw1eFhiLjE1gnCKcBbaF7WtF85Gc4kcJ4hbGLXtEPIUf6QYqLLZ/g3L8UPUtkTIGUypYCeVqYXthVHbXtwoURzVvya+EBb7OGLzhS68rKKtViwXsrzxknRQyAZX+i5t53NpszD24khOwsvCbNtWmqtgvpDveNHQHMheIZKVT/SqjMFmZgibgL5hrm0SMkRr8XWJnbOEyKzApcNc3y6M8y/bcbITgYSJ5xHca+QZebcjKexG1x4vjNtenD3Cc4fwmHDYmzzmmulUYIM+QehSFfIGI3BYWIJW4dMObdUmsMEcR35GMqHis98LY+9ZNQhrULfABicLOffFQjecKfwQaBz+En4T86OQn98irK+bimu1kkvgv4b//ala13NcYLdzXGC38zdM28pDbDwo4wAAAABJRU5ErkJggg==",
	stop: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAAB/klEQVR4nO2VsY7TQBCGx75Ag2ig4ClokGhoKHgNkCguEVS8CdTQIPEMPEaEBLpHiBJFjj3r3bXX3l3zX3FeMEvCxVYKivzV2v6934x3Zkx01lkjldxmAJASUZIkSXeED3RjxqRo+k3+Wv/L11/fmsjBTYqieC6EWPT3Znt8MyKi7Xb7zBjzNcuy+6OhAFIACTO/qOuaAYCZL2NoWGdZ9tQYkwGAlPIHgAcAkqOhAC6IiIQQCwBQSrXOOTDzPIAiWKG17rqug5Tyy2azuReCHpUlEVGe55fOOSil7BAawwCgLMtPg/cnneOMiIiZ5845aK2t9x5lWb4siuKxMYZjGICLSbB9UO89qqpCURSdEEJVVYX+k58GFkPLsnxljNFSyk4IAWOM11q/HwM72Fv75L3/BqBNkuQnEdk0Tcla+z3sNbnhh4qqUVRVhbqu0TQNpJSd9x55ni+IiJbL5Z1Twn5VoxDiAzO/7qvXxS0zFZYSEa3X6z9goUCIbvrUWguttbXWDqHjCmc4aYwxudbax6V/dXV1l+h3yyilXNu2EEK87QfD8fURT5o+s4/hWcggnBkzz9u2hXMOUkqhlHo0arSFLImIdrvdO6XU52HmkW9GRJTn+ZumaVbM/GT4/ihFv6eDEQffarV6GLyjYcPNjok2QCZlNlUnGWtn/fe6BjOqYn5X7L9uAAAAAElFTkSuQmCC",
	share: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAACiUlEQVR4nN2WvW7UQBDHZ9b2+YSOi51nQKKiTJOSjxfgBahpKFEaSsQ7pEJAw0tAGRFFgoLqpERKpEhEjrxjZ5Wzz/b+KbIXWSLnu3OChJjGXzPz2/nv7qyJ/nfjPkEAPBfbMDPudkh/wrjreZn564KYGXmePw/DcPPo6OgzM18AUMxs1wEvhTkZKcuyXTgzxnw7OTnZdD7qLmGqDRORmda6tNbCGLN/fHwc3wm0DRORXQDQWs9EBFmWIU1T2zQNjDH7aZpuzGNuA1QAPBF57yqzxhhora3WuhERMcagrmtkWfZTRDbdIBdCV5EAAH64+19VVb0OggDD4ZCttS/quv7ieR4BOJhOpyX13Gpz0vViEZGXSZJspWn6qKoqVFUFEdk6Pz8f53n+ph3TG3iTicjTsixRliW01k/Wje+UFMAQQJym6QaA0M1p03KxToVBkiT3AcRnZ2ejtYEAfFfNKyI6ZOaD09PTkdvc15L5vk/MDGaeBUHwgYgOwzD86HLcmLuz0yil7hFRzMzEzHMQWlW2++gGEcXuutA6gS4xAFTzd03TBGEYekRERVEELd/a+da9gXQlHxMRAwARked5SVmWX4mIfN9PALCTlYmIW0r0Al7baDSyRERxHH8nosfz926uVj6iVu59SikfgA9gMJlMwslkEgIIiMh3i2yl/bdqhRiPx0mXg9Z6dmugtZaJyDLzUGv9jpmn1lpWSrUlZLqS9IG1dumZ2AlkZkVXso+jKNrp8r28vCSlFAEY9gFaAJzn+aeiKJ4NBoOHIlLTgnliZvi+r8qyvGDmt51FdH2c+wCIRASLljwARFHEe3t7xfb29nSFnDdbn86/7NRfmnBd6F//bfzn7TdXVcWzva+xYwAAAABJRU5ErkJggg==",
	newtab: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAADCUlEQVR4nO1VsY7kRBB9z257Znc8zLDHIRFBBiHB3okQhAj5AhKEiC8guABICfkJwk0RIKILCViJiA0uOV2EtLtMe8f23NjjrkeA57S3O+uZWwjvSS1L5ap6Xa+7q4BX+J/BbQ6Stvq8kJDUrXcjKb5NTN8mXV8wySBpD8Awz3OR3JhIkqbTKbz3InnRm/OGBATAoii+TpLky6Zp9sysV1qScs6J5M8hhIfj8fjvtb0v7rmMeZ5/I0lt22pXmJkkaTab/SopkhT1VrjW/vz8PHPOPc6y7G5Zln+Q/FFSRNI617b7RgAikpEkA/B+mqafRlHkQgj3R6PR75JikuGm6thVd+C9P5Ok+Xz+sFeSSzg7O7vXNI3qujbv/ceXFVvjWslrbgDWBexLct03mc/nd/M8fyKp6GRPJGXHx8dJkiQTSWvlNlZ1E+E6CJKMZAvgGclVXddLM5sAyADEJFcAnh0eHq4khavxL0P4AoqiuJPn+evOuTsk2+6CDL33UwBvdNJtffS977BDCwBmduyc21+tVgRwUJYlST4A8IWZxfP5/BOSZRRFMLMbk+1CCADY399/O0kSAEBRFAghIMuykXNuBABRFO2ZWb0tzy6EEQAsFotvnXNxCGEo6cFwOBxVVfUIwKPxeJw0TfM0TdN3ukvz3wmn0+l3a4P3/vPhcLjXNM1Pk8nk+0v297YRbr003aOOJWWSBqenp28BOAAQSXpT0kDSa5Icdpg+fRUKAMxs0XWKsrP/NZvN7gNIST4hWQOoASDP8zlJmJnatt1IvpFQ/+riQgiB5Afe+49IxpKCc04hhOri4sJIvuu9H6z/SfqwbVtzzkWDwWBzO9tAFkui9/4HSSqKQsvlUsvlUnVdq65rrVYrtW2rro09X1VVSZLyPH8saSSJV2fjpjM0AIjj+KvFYvFLkiS4OgbNDCEErC+IJEiCcw51Xf8J4DOSFQBeHU9bD7mqqntpmmZlWfb6OecQx3E4OTn5rWtz18h6sUmOl4jduWVew9HRUdyd667rVpt8hVvjH9tHTdc+UNHdAAAAAElFTkSuQmCC",
	home: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAQAAADYBBcfAAAAIGNIUk0AAHomAACAhAAA+gAAAIDoAAB1MAAA6mAAADqYAAAXcJy6UTwAAAACYktHRAD/h4/MvwAAAAd0SU1FB+oIBRMsCFUv1wIAAAAldEVYdGRhdGU6Y3JlYXRlADIwMjYtMDgtMDVUMTk6NDQ6MDgrMDA6MDCd0orgAAAAJXRFWHRkYXRlOm1vZGlmeQAyMDI2LTA4LTA1VDE5OjQ0OjA4KzAwOjAw7I8yXAAAACh0RVh0ZGF0ZTp0aW1lc3RhbXAAMjAyNi0wOC0wNVQxOTo0NDowOCswMDowMLuaE4MAAAGvSURBVDjLndTNb0xRGMfxZ2YuCzSNSVUXUgmqGiJCQmJjwYKFVS0kbP0b/gGxsPISXWgFGxIhEsFCvVSQCAsRqxKNdOGlSVfM9GNx78ykM3Nnpn53c5/nd77nPOc599yI/1ShfVrXIcUOWF8MNk/SUdKn3xWPbU+j3rGyCfDMWE9ohm0wqaYZu7uiGTbkFvjkOXhrX0c0w4bdBe8dsMkd8MHBXDTDtnkE3tgrhI1ugs8Ot0UzbNQ0eGmXWm7ANTDraAuaDdnpBZi2o46FsN5VS/jq+DI0s/d4DZ4Yadj1M72oijnjdS+z9nsH7tm8vKDMX+ecP5h3KvOFcMhHVN0w2NqCDF3trEX8cEYiihExEpdjLCJ+xUKcjP7mz7oQEVGKE7E2vocox/k4ls7X55KKKTP4Zrj1tIRVHmLOBYue2lIrtey0IffxJRd8gFlbjRsVIomIiJ9xPZL2V6yp6r9xO30tFhrJFagQSUr0fFnrK3QvL0dJSx8qbdevNCebwTVxJOZb6hBJ+v/JBwdiImfDSX5YqrUrV6V2YDUm41UsdWzn71hoBNkmeteKDrxV/wDUNmqziiwduwAAAABJRU5ErkJggg==",
	bookmarks: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAAD9klEQVR4nN2VT2gjdRTH3/vNJI3NJKZIi7KHkoOwuD2IK+LBlQraw4IHkV4UFC8eRBCPnnQ9qujV9eZJaPUiqOAWuwcF0d5qFE8BPSxJmpk3md/8SebP10N/U9JsGrrS0z4IGea93/fz3vv9fm+I7nfjixICoIhIzXHlzIyL4tyznbtCAEzHFZys2d3dxfb2NjFz7nneZqvV2vQ8r2BmBQCNRoO11l+urKx0AShmLs4F2t/ftxf4LQCW67ofAUBRFJg2rfVWGUdEdKaQCSqzygA4WusnATxVrVbtPM/9SqXya6fTOdzY2JiISEBEme/7mdEt6vW6AjCZ1lyUuWLmYjAYNOr1+rtxHL/pOM6l2bh2u/3H0dHRB0SkANhERMxsAyiY+dQWnAksYf1+/wnHcb6o1WpX4zgmEfkFwC2l1JiIHrIs67rjOBvLy8tfi8hAa01EZAHIZ0EL2wiAe73ew6PR6A4A+L6/Px6Pr8yJtbTWW1EU/ZvnOVzXLcIwBACISDaZTIogCJ4rY88EEhF5nvedgX1VtgoAi8h7eZ4HruteK9f0+/1HtNaHSZLkItL1ff9DrTUAYDQaPTsNVDMwi5kLz/M2Hce5HkXRnyLyFjNnAGrmAleVUg4d75kCUF9bW7uTpum3S0tLipm52WzeyLLshSRJIgDONGPeZCBmftW2bRqPxzfX19c9ABUiyoy7OM4NqTnBEQC2bft2GIYHzWZzXUReb7Vae1rrFwEMynrmAQsASwA2kySZKKW+Nxc+n4qZEBEsy3IANIjoQSKqNhqNW+Px+GOTzDUA1urq6k+tVut3U0RxCgiAmRki8gARXUqSZJymac+0sfwRgMdNO38QkWGWZUci8gwAValUekTESql1Zs4B2CbhE7vrWgCAUqqYDZzyH2ZZ9jQzd81BYGb2mbkYjUblkC5HWLFwcANgALaIHKRpmoZheNUcjFNHutvt1uas4yAI3gZQiMhn5v1dBc3uocXMGRHt2bZtJ0nyMjMXnU7nBAiA2+12YhIpk7GZGWmavmIq/rEMP7M6I6aIiEaj0eUoiiZJkgyGw+GG8VXLNk/9KwBVIiLXdV9L07QQkb8B1MqqFwKNiGUEPgGAMAwPfN9/dDqpchqV70RkK45jL01TeJ730rTOeYBsBG3P8342n5ie1vqNMAxPDe8kSS5rrd+P4xgAMBwOP70n2BxoMwzDm+W3TUQiz/Nui8ie67q/lXMziqKx7/vvlLBztXIetHwOguD5OI6/CYLAm/m4/hMEwedBEFyZXXOWLQwoBcq7JCIrSqnHarWaNZlMdL1e/4uZ47IyZs4X6Z3bTJvmzt1FvosAswFYOzs7/2+v7nv7D6hZPMoW7YwgAAAAAElFTkSuQmCC"
};
//* The same glyphs in ink, for a lightweight theme whose text colour is dark (applyTheme): Firefox
//* 52, Pale Moon and Basilisk switch their toolbar icons between a light and a dark set on the
//* theme's text colour the same way. Generated from the set above (luminance inverted).
enyo.JihadIconsDark = {
	back: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAABN0lEQVR42u2WTU4DMQyFX1J7pnKCR5lWmkt0hdQNl2FVBJfhAJyDDafg5wzskCo2XUDLmM0gjVjQojYjVeBNFEXJZ8fJs4F/O7CNDnCG70Y3hMP+2zwrlACgruuzoihuU0onOaEEACmleVEULwAshPAEoO6Abtcr2RW2SSnNV6vVHRHVzjkAeJhOp2+HjrAf2VJEPgBYjPEmRx63wUZHC/ODw2KM87Isl+Px2ACYiGSBfQFZVe+991aW5VpErveB/fQtHADr8jdh5rZtWxDRY2+vZdFaVT333lsIYeO9t6qqLgBgNptxNoFX1QURmYisichUddF/wVmkrAd9/7NQNwR0zcwWY7zq1nxWKDMbEVkI4VVEmm3laW9oVVWXzPysqqd7lLzfCUfTNJMh+xo3RGQYsnk6LvsEXq9M3ABkKKsAAAAASUVORK5CYII=",
	forward: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAAA9UlEQVR42u3WvU4EIRQF4MNPIDlD7oRmnmAqe2uLfQ67XVufZ218I9/En8JmJ4vYUIzR2OhFjXsSEgLFx70UAJzyw7EAXE/so7keJiIXKaWrtuY1MSMimxjjI4AqIltN1AFAq6ySPHjvq4jsNFELAOM4br33leTSA/XtHnf/HrWqqLW2kizd0JTSZYzxmWQheRyG4ewz9Msncc7dATgYY16WZXGlFKpVl3M+DyE8kSwAakppP89z+O6WrrGHFXbT9k0bXTD3ZzELANM0dcOMiGxCCPckj5rYu9eivRh7LexNS3PO1yRv15X3+mIYbWyNWpzym/IKbc5JmxBPCKEAAAAASUVORK5CYII=",
	reload: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAADgAAAA4CAYAAACohjseAAAEEklEQVR42u2aXYhVVRTHf6OTFo7KoIY0fy3ED4qacUbUHAg0plJTtESfmpfQFKKX3nxIcSC1xyJF8FEfIskoHEtUFBMcdBxHAsEapIml5Rg5okkfij2cfXGzuTP33LnnXL2Hu+DCPnufs8/+3bX3WmvvdWoGBwfJsowi41IFfNxF0nOZBZQ0HTieSUAHdwKYkTnAuHAAtSkNYCzQCiwBXgLmAFOBOqAGuA38DvQBPcAPwCkz+y/mK96NA5c4oKR5wEZgHTBxmFvr3e95YKWruynpK2C3mV14rKyopBZJR4BuYEMBuOGg1wM9kr6TNDeJsdWWCPYUsBN4Hxg9xG19wCWgH7jr3jnF/V4EpuV5ZinwmqRPgY/M7G7ZASXNAQ64NRbKKWAfcNjMrsXopw1oBxZ6TaOBD4E2SWvMrK9sgJIWAp3ApKCpE9hqZufj9mVml4HLwC5Ji4HNwOveLY1Al6TlZnY29TXo4I4FcAPAajNbUQxcHtiTZvaG0+Ytr2kScNy9Oz1AN506nbnPSRfQbGbfJGX5zGy/01y3V10HHJI0KxVAZ1AOBJo7CrQVWmcjhPzVrc0ur3qyG0NtGhrcGRiULuAtM/srrYjFzG659XjOq24CXo3bR02cDa+kFuCs5woG3LS8RhlE0gwX8eT86wMXEeX+iJpSNbgj8HPvlQvOAVwBNvmKSWyKuvDLN9udSRqUIiC/AE6mYUU3BtdbH+FGoiNRR+92Bev8CKUUPzfSLU+awXZrEDjvqyS4OIBLguvDlQQXJxZt9HcFCVnO5c5ZlyKtwBOufKMUwNle+VJC1nBPOa1SoSn6tFfur8Tzm0KA473y7SwCVrwUAvS1NiGLgANeeXoWAX/yyi9kEfCiV54p6ZmsAZ4Irt/MGuAZwN8Rt2cK0Mz+CcKqVyTNz5ofDEOrbZkCNLMe4HuvapmktysFMO6h01yik61aL4JvNrOr5RikpAbgHa/qHvBZnHRbrFDNzHqBz72qKcBBSXVlgBsHfEt0bJn71cfNJRYTi24O/OIC4Os0ISWNBw4BLYFv7kjSyOS0+DewFvjDq24jyhk0pAA3jegDg8Ve9W/AKjP7N5XdhJn97Jz9nUCTvZLWJAi3FrgAzA8C/5Vm1p+4kckzgAVESZjJQdMRYMtI0lxevx+7mUGguRXOopM6oBvMLBcENOVpPg3sJzoktgL9iChP3w4synNLL1EO5JfU3MQwg3sS2A58MMz5zhUeprBzU3si0EB0qPXsEM/dAz4BOopZc4kCeqBNDnQZReQNhpAHwEFgm5n9WBZHXwRoMw8/I6kv8vHrwJfA3iTAUgH0QMcALxPl8RqJjh+nEh1i3QduAn8S5ebPEeUaT5vZ/UcSqlWyVL8XrQJWAauAVcBS5H/6XlDd0tcfPAAAAABJRU5ErkJggg==",
	stop: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAABx0lEQVR42u2Vv24TQRDGv13vzp1mhzmdY9kv4NI0SDQ0FHkNkChiK6nyJlBDg5RnyHMgwTPQIUgkaPLHDM06OluXyHd2hTzSSafT6H7z7XwzCxziEB1jsEWOz49tkQcAbpeC/CPvT+X1hnoAUNXXIrLI30JLXgCA4XD4iogu67p+1gfqAThVPS6K4gqAqepJCzQAQF3XL4noBwBLKX0DMMxA16m3WZkx800IwVR13gA1Yb+Yeemcs5TSxWg0SquiOx9pVVUnIQRj5tsN6BoMgInIp137GHIf5yuo995E5I2qPieiqxbYYFenPkC991aWpanqUkR+l2Vp+cj3BluDishbIvqTUlqKiBHRPTO/7wLznbbEYPDFOXdjZn8B3JoZQghfG/+yvanLBrkuy9KKorAYo6WUlt57q6pqAQCz2SzuE9Z04wdVfZeNdNcyMv3X2ng8XoM1DAIRWTwyMq4PzKnqMRH9ZOb7TetPp1PaGJm7GKOJyFlW6TvfIqtNk5V93HTjqmeqOo8xWgjBUkrXzDzputoejrSu63Nm/txU3tbnqqpOY4zfVfVFnwloG5unKvYAMJlMjvZ1J25TrdtFWd9wOMR/H/8A1M9qP6IS71UAAAAASUVORK5CYII=",
	share: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAACSklEQVR42t2Wu24TQRSG/zm7Y6/WJyeMm1hpIkVIpEFKkxfg8gK8AA0NDSWioUS8AxUCngNqUCRcUKRJ4Q4pDVpkxdnLORTMRhaRL9hOhPil1c5oZuebc5sd4H9XssZ3CQC7iU26Bf2NghwA9Hq9R977J/v7+1txjK4DlgAAM7+JrrQ8zz8PBoP+pqGuXayFMXMpIhfOOcvz/Mvu7m7YFPQKTERKZjZmNhHRFioi25uIKQFImPlttEzzPDcRURFpmPlHnudGRMbM35i5Px3rWQsukhHRMLa/p2n6vK5rm0wmjogeE9FHVQWA4yzLLta1cDpZnoYQjkTkbpqmlqapMfNRCEF6vd7LaysTZn7gvTfvvYnI/VViNE8ZgBAToguAiKiZGtdoUSeEsAUg9Pt9XgWYAoCIPANwCuB4Z2eHpwAAgLquEWuyrKrqHYDTsizfz1s7nbcbVc0BBFWFmbUgA9BMtVttAwjxPVPpApc2MUury1M7SXxVVQkAdLtdf+kqojrOrdcBtjXlnHMGAE3TnHnvP0UPnMVxU1UHwMX3ysBLjcdjBYCiKL4CuAcAVVW1sVr6N7U00MzSOJ/29vYcAIxGozaJdNn6WxZo4/H4rO2MRqOr6U5Urg0kIvc7VJqJyGtVPScip6r2R5xNVW8753RdCyk+UhTFi7knRJbBzEBE2SpAjRn3odPpPKyq6o6I1LPipKqmquS9/6mqr/7mfnJFJycn7uDg4JaI2KyUJyIrisIdHh5OhsPh+SYvTGufz+4aoDdydfx39Qt4pss/HCZquAAAAABJRU5ErkJggg==",
	newtab: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAACqUlEQVR42u1WPW8UMRB9Hns3m7UzYYNCC00ERZBogihBCCkNfwEhRE1JAbSU/An+AgKJKgUFBUg0R0MDVBSAIpa7Y7O2xzQ+FJTosvkQFSO9xmvvzDzPvDHw307Y1Ant2W3pOAHpI55Rx4l+EUDFzElE9t1PRKltWzBzatv2x1HoUgCUtfaB9/5uWZaLRDQ3OBFJGS+01vcnk8n3oRRrAHDOPQSQiCjlQwdCKZUAJGZ+CYAy5maoAKBpGhdj/DCdTlfrun4nIs+IiERE8r4wY3MXBMAl7/1NETFa68td173JCcS5FDvnVpj5K4Bkrb0/tFqaptkwxqSiKISZr+9XeDSntAUAlFI1AAOgBlBYa1edcx8B/My0FwDc+vp64b1fVkrNAt83KxpQUJIp/AXAl2XZEdEyAJej9wB+jUYjT0TxoII0Q+my1p5WSsUY4zKAoJRKRFQx86m2bRcAfBtSkUMchkztWxGpc3usWGuViNwDcEcppZeWlm6IyDilhEwrjpVh13VnQwizbKG1xnQ6tSEEm/twkYh2TiJDAoCqqh6JiCaiCsC9rutsVVVbALYmk0lRFMVn7/25E3M4Ho8fzxaY+Xbf94tlWT4fj8dPAGB7exvMfGEenYdxqLOm+qZpVmKMK3n9DICFjOkQbTYHjRkimuaeGudMvjDzZQAlgI8AdjIgIm0umqS1Ht4WWT8NEUURucLM1/L9xRBCEpGJc04AnGfmhdk3AFe11hJjpL7v46HmGTM/BZDquk5FUfwFY0wiopRl7A+qqkoAknPuAwA7mzqDBqwx5pXW+mIIYW2PBCkFItrTbyklaK3fG2Nu9X3/Kd9zOtQArqpqI4Tg6rqerw4hIMYY19bWXo9GI5//fajnhjrCe2aIRs+3zc1NnakfCoX/9i/tN3/FGh+cWyfRAAAAAElFTkSuQmCC",
	home: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAACAklEQVR42r3WzW+MURTH8c/tDAs0jabKQipBVUNESEhsLFiwsKqFhK1/wz8gFlZewoIKNiRCJIKFeg0SYSFihRDpwltiReta9I7cPqbm6dMxN7mLec7vnO/cl3POpcMjzEYcY2weJJQP01UFFkLoDiH0t/ojlUeM8c9ED07iFtYUbG2H9eI0Ypp3Mdw2aCHQEpzNYI35EBvmDC0EWIaLGeQV7mW/n2JzZWjBcQBXsuDPsRXLcTn7/gLbZg0tOKzGzSzoE2zK7EtxIbO/xo7S0IJwCGNZsAdYn2uSrg9nMt0b7GoJLQjW4X4WZAxri7BMvxin8Cvp32HPjNCCYSMeZ7DbGGzm3CQ/j2Ey+X3AyF9+hQ9b8CyDXcWKf21PwbYIh/Ej+Y9j/zRNJt6Ol0k4ifPoL3MBCpr5OITvKdYnHEQ9xjhVS0MIgziB4RTjC75hXwihp1WBbthCCDXsxUJ8TMBeHMHuvPB24zgmMJqqR8R7DJTJqaSZhxvZGR5NK72DlcUt7cWBVFWuJae3FYDXs/RYhREMNTj1zOEzzoUQ6rNpWy167c8Y46Vp/bDJ2QT/aYQQplbYgLa9kTZ5EXTp8Ki3ugvp5pZd/UTyqQxcgJ0hhPESuxFTvP65APuyJ0Vbdm0mYy27sfWKx1UrC5xMb5dHqd1UzcGvqTzOnHOdSIuOj9/s87uHrHNeowAAAABJRU5ErkJggg==",
	bookmarks: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAADlklEQVR42t1WTWgkRRT+qrq6unxdecPEi5LA5hBhcfcguxI8uBJBw7DgQbwpKF48iCAePflz1EWvrjdPXvQiqMENugcFiblFFCEQ0CFLiDLsbKfMdPdUebBm6R1nNrOai1vQdFPv5+v3/4C7/YgT1CXjM36GAML/wkIRLbgp0+l0wvr6OgAMmXm13++vMrOPfME5J4joo36/vxvv/ExAKysr6jb0BEDCzO8ACEKIEF0YAAQiWmvwQc0QF7+5uVkDsET0sBBipSxLlSTJ9bquv19aWtre2dkpvfc3ANRzc3N11OudcxJA2VSojgNrt9tzzrnXALzknFsYEauqAgB0u90f2+32m1VVSSGEAgDvvZJS+vEQ3A5wBHbu8PDww7Isz2dZBmb+DsAV7/0AwL3e+4vOubNHR0efMPMBEQFAIqUc3kl+SABifn7+vjzPrwEI1tpv0jQ9Myl+RLSWZdlvQojAzN4YE6JMrZTyRPR4M4bTAMHMn0fBjxueENba14UQN5j5wkig3W7fT0TbaZoOrbW71tq3iSgACHmeP9YElBMyzjPzqnPuojHmJ2Z+GUANwMTM0yEE2yj0vNfrXVNKfVZVlQQgiqJ4S0r5pNbaCSHsP6wZP9775+q6htb68t7eXg9AGkERaykIIar47QCIuq6vEtFWURSnmPmFoig28jx/CsBBlAuTAD2ATEq5qrUuvfdfxOAPGzwlgDAcDi2AOQAtANo5dyVN03ej4gsAkl6v93VRFD80dN8CKAAEZr4HwIIxZpCm6X6ziAFASvnQ3y/5JTP/oZT6nZkfBSDrut4HILz3p+JPqlnKInjvvZRyWlpvK6Ue8d7vSimTCHB95OqmNWN3U/ulstZuKaUqY8z56IVbUnpxcdFMkBNE9AoAb619f5pBk7K0BrBR17XKsuwZAH55ebkJKLrd7lEjS5OoOCilno3gXzUT5biiR57np7MsK9M0PWi1WmcjTTfiIRr8Otbt80opb639JZaQmLXbJFHBJQDBGLNlrX1gwqC9qcxau6a17imlAjM/fVxnmTb3FDN/G0fMPhG9aIxZaDKmaXqaiN7QWgcAodVqvXenYOOgbIy5PCoLa61j5qvW2g1m3hz1zSzLBtbaVxtg4j9tA0T0hNb6UyLqjQ3XX4noAyI6M+sGIWakhxirdgjhwcFgkGitC+fczwD+bFg2PKndJ5nWd4+hncjSlQBIOp3Ov47V3X3+Ah/mOHMuGFg0AAAAAElFTkSuQmCC"
};

// Dark reload/stop for INSIDE the light URL bar (the white nav icons would be
// invisible there).
enyo.JihadInlineIcons = { key: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAADgAAAA4CAYAAACohjseAAAAIGNIUk0AAHomAACAhAAA+gAAAIDoAAB1MAAA6mAAADqYAAAXcJy6UTwAAAAGYktHRAD/AP8A/6C9p5MAAAAHdElNRQfqCxsTLSsZNc1NAAAAJXRFWHRkYXRlOmNyZWF0ZQAyMDI2LTExLTI3VDE5OjQ1OjQzKzAwOjAwHOWo4QAAACV0RVh0ZGF0ZTptb2RpZnkAMjAyNi0xMS0yN1QxOTo0NTo0MyswMDowMG24EF0AAAAodEVYdGRhdGU6dGltZXN0YW1wADIwMjYtMTEtMjdUMTk6NDU6NDMrMDA6MDA6rTGCAAAC5UlEQVRo3u3YzWtcVRjH8U8mL8ZoKGKjNLYBJSguBXEh3QRFSbFkpRSkBd+wXbmom0K76UrUneYPaArtwp1goougLhSpIEKyKNSFYimNJiGLBCWZZFycGZLc3LdkxpkszhcemJlnzj33d+89v/M8l0gkEolEIpFIJBKJpNDV5PgKHsJg/fMaVrHRaWHNCOzC0xjDSTyJIXRjGXdxC7P4FeudFrkfRvEp/kCtIJZwAy92+qTLMoH5EsKScR8X0d9pAXm8jcUDiGvEunDnBzotJI2JJsU1YgOXBTM6NIw62GOZFSs41WlRDbqEx6pV4hoxiyPtEtGdk3sGH+WczD18jS9xRzCRoRJzDuMX3G6HwJ6c3BhGMnJfCetpHlXhbh8X3PIC+nKO+wBer4ustUhHTfCJf5KJrI2+gim8mZL7CW/gz5RcPz7DuwUn9C/+bqHAKt7Bd2UHDOIHe9fPJt4qGPsc/tL6tZsXVYynnUyWZQ9KX09L+LlA4G/CmmwnW1mJSs7vaQZUVVxbbpb4T9vIErgmFM5JHsWzBcc8hqc6LaxI4KrQFSTpw1mhRcriDE4UzNuobHZG1V7TqebkksfYsk8uya4rP8YjKeLL1qzfChXNeD1exTm7zWkDV/BySq4meMFrO8aX2YN38YJgKlmu9T0+FGrV9/GFcOeLxG3hvZT5hvF74kK+kpGrCXtxUw17n9DPlSmi92Ppc0JRkGTE7j5z3bb1J3M1TKO3SEReZb+Oz7FQcIwe5aliUvr6/l8oal1+xCda947lJq5n5BqP/qYmjCNJmas/KVj/ByX/n8WMYFxrGflFodx6sP59S6hXCWstOXdeo7BvBoTiesXBGt0pPNHE/EO4JnQv0/gGVzV3wfdQEax9ViiWy7jlHM7L3zfL0LiDvTuilLiD2OwRvITTeB6P42Hb70WXhTZqpn6122YorRLYoIKjeKwe3cK+uSC0QoemHo1EIpFIJBKJRCKRyB7+AyGcXygb1TioAAAAAElFTkSuQmCC", lock: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAADgAAAA4CAYAAACohjseAAADbElEQVR42u2aO2sUURTHf/OIjRoTkohiEwSNL0Q/RRqRQGo7sRNrtTIWNjaCWFiJfgBtBMXCRhBFrCIIoiJIQBKjJhKT7M6MxZ6Lh2FM5nXv7MIcGHaZnXvv+Z/X/Z87C6200kqT4jW4VuJi0cABqFA+49Rvvlo/GTQPegIgSgHaI99/A52UoWMbQD1L4Iyie4EZYBo4DkzI/Z/Ae+AZ8BD4oowQ93NO+/IZAleBbwJ2q+sXcBPY7ShtKoPbD7xQADrAOrAp3olT98xz78TLfQnSl9DcB8yLwptAN4cHuwroAnAsZbC+2GoCYAh4qcBF6vs9YBY4ARwFzgC3gRV5JhKvJsAnYEQZrXEx4XQ5A9xr4NQWYw8CTxRI48m7/RKqxsLjwHLKE2+BnaroBOIVs/+Fap7HKlzNHFP9EKpGyQuqoMTAhsqloRzjJ4AlGWu8eCP1TKPh+UiUWxfl7hdQzjwzJ2M35PNNA3QyMzwD4IPKvwQ4q2haHiN5wGmVi2Z/HKsKso74HlaKGEAfRck8rMRQtK/AquiUyLzj/QAwrSyKknkFImFEFaXawtK3nJtFx9Sujy2AiaMxuStY3R2Jl7q2G+9tM08jAAPZmDsZv3XVxr2dmJ4xax5DGsKybVRYIbS7isWkrTwCjIoRohxzxaoSaxkTbtpJ9ZlWG16j0CxwBZhU5NjIak7v8Z+OH7UXLgC3hJ9ab4hNdZzJ0QbVfV20TcA91RrNK94YZygTl7yy5ulImC/J5m+NvplJR4EfSgHbntNrHCm6vZXdB8vmQVJhvys11q/ozSISqTCPHK3prJlMJHfX6Z2JOuvUXQCMxfp3pEs/DFyrGOrYLjLLOYuMYTTPM+Z7kHomT5GZclVkihLop8Kadsg1JOcw1kh2nWQ7j9dPiqdM996Vewx6iOozz3Oqik4LnYtyzFEpRF0ANM+sCWcF+Jw6fxnYHNSypoy0gaMXoC4B+jka3IEGWJWqDQRA54e4oUNQw8ArKRqTrgzs8tw/AA659qBfIZfK8tLY5ZphyZDzG8j5UuuGJRZZAb5LTsUyR2Ixf43H/9D7U4NV/mr6uPMNHDrN2T50SofZJXpvhKItDo2qnsVEwCJwnX/vLryiIVA2dBJgF3DAskEXhfs6l2AQ1vJqKAK22YlzetdKK620klv+ApEHo1gvv6f2AAAAAElFTkSuQmCC", reload: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAADgAAAA4CAYAAACohjseAAADxElEQVR4nO2ay0tVQRzHP9PLpKxVEZkakQaRpUUaQpBB0GMRFEGL2kQQIf0JUYlEraJWUcuWtewdIWb0pNIWQWGBi6S6YtENobJ+LeZcmnvuufe8Zm7d8gsDc65n5vf9nJk5Zx4qEeFf1pQ/bcC1JgH/dimlFpf6e0UDKqXqgdul7qlYQA+uF1hS6r6KBIwKBzDNkYEqoAPoBJqBZcACYDaggCzwDhgCngL9wB0R+R4xxD4iwAEgItYSsAY4B3wCJGYaA84DrRHiHDXLlrzXEthq4EYCqGLpGtBiAzBVF1VKVQMngC5gapHbhoAXwDAwjh4W87y0AqgLKLMZ2KSUOg0cFpHxxCZTtNoy4DnBLdAH7AcWRqynC3hQpK5BYGlZuyjQDowGmLkMrEnx0DYQ3NVHgbayAHpwWZ+B98B2G+PZi7GHwhdVFmh3Cuh1J3/L3Y/SFRNA1gOPfbEyQKMTQKA6YMzdBGbZhjNizvUeoBlzAOhxAXg6oOWcwRlxa4BHvtj3rAKiv3MTvjFnvVuWiL/ENyZ/2gb0v9m2lwvO8LA74O2aHhA9/cr7FJQbzvDSGxcwymrigO/6SIQyrtQdu0TIE6siv+/3WWyNeuA1RbpdnJSmBTvQr+qcLsR+ggGKs55LqzDATt/11bQBywkH4QvelUZ+SERGLMTcClxMWUcHMN3LZ0rdGAbYZORfpHGUk4ictVFPVIV10flGftilEVcKA6wx8lmXRlypInfV4igM0Gy1OS6NuFIY4AcjX+/SiCuFAb4y8stdGnGlMMBBI79UKbXQpRkXCgPs9V1vc2XElcIA76Mn2zntdWfFjUoCishX8qdV65VSa91asqso30H/1OqYCyOuFAooIk+B68ZPW5RSO9xZsivlLT5L36RUC3qPMjc5z6BPgd66s5YXvxa9GZzTBHBGohy3xViBnyJ/Jf0QmF2GfZhZwBNf7J7I5WMEmonedDUD3XIJiZ7s+zeaBoAZ1gG9gI3o7ulvyVoHcHUUbviOAA2x6kkQuI3Cw5cMsNMi3C4Kz0A+k+DkKqmBtoCWFPTbti1JnUa9twLqHQFWJ6ozhZnGgDGZS/3o/dRFEepZBBzEd95gpGfA4qQ+I30mikkpNRM4Dhyi+P7OG34fYX/xfpsL1KI3tRqKlJsATgLdIvItsUlLY2YVcAXfoUjC9BO4BDRb8WajEgO0FT21G0sA9g44YwvMShctJqXUDGAdsBHdDZvQ/whUA/wAPnoP4SV6hvQAuCsiP6x7cQH4N+m/31WreE0CVromAStdvwC9z4Jb+d27LgAAAABJRU5ErkJggg==", stop: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABwAAAAcCAYAAAByDd+UAAACXklEQVR4nO2VsW4TQRCG/53ZQ0LCgJJHyBtgWfJd5nQOPIPLFEiJhWiQeAHnKlpEgxIXUJOWJuVhUxoRpFyZio6CDiXO7Q4Fd9LhOMnFoUHKL22zmp3v/rmZXeBWt/rXGg6H1O/3uUEoATDlWlpUBzeJK3V9aAUQkUREBgCQJImdj6v2wjCMkiT5GEVR69rQEmZE5Ekcxz97vZ7Gcbw1D63BOnEc/9jY2FAR+dbtdldUdWF5z30xAOR5bgB4AGvM/LAoihkzj0TEZFk2qkBZlhVhGHaCIDjw3j/w3sMY87XVap3u7OwYADqf+0Lbw+GQ0jT1URRtBUEw8t6fEVHgnBtMJpNR5ayCWWvJOTcaj8eDWu7mwKpkWZYVIrLNzHs16CYRHarqJ1W9X4f1+33e39/3i2BXAueh1to95xy89x7ALyK6Z61FURSNYI2Ac9BNY8xbVb0LgIjIqeqb8Xj8sgkMOD8/l0pVvxhjTvGnoWYA4L0/BIDj42O6CtYIWLkLw7DDzJ9VdcUYY4nojvfeWGvfi8hgOp2etdvt4EbAOiwIggNVbVlroaqvVfUpM5NzrmDmXRHZnk6nZ4suh7quHIvLWl9EBsy8u2BkFo7EhcASpiLymIg+lDCut/7R0RHneT6rRsY5VxCR9d4/Z+ZRr9fzaZr6RiUtbxoFsEZEKyVsr976eZ7P2u12MJlMRs65ARFZYwwAvDo5OVlN01Qvq+BClwCwvr7+QkTe1fb+SlL9syiKniVJ8r3b7T6qn7+u6ocufOuq5J1OZ7UWu7QIzea1gizlbFndyNmt/g/9Bn89SYCL2k6MAAAAAElFTkSuQmCC" };

enyo.kind({
	name: "JihadBrowser",
	kind: "FittableRows",
	classes: "jihad enyo-fit",
	published: {
		//* Current shell URL (mirrors what the address field shows).
		url: ""
	},
	components: [
		// Toolbar built from Mochi controls, laid out with FittableColumns so the
		// address box (fit: true) absorbs the free width; the buttons keep their
		// intrinsic size, so the bar reflows on both TouchPad models. Back/forward
		// start disabled — enabled from page history state (onPageInfoChanged).
		{kind: "FittableColumns", name: "actionBar", classes: "jihad-actionbar", components: [
			{name: "back",    classes: "jihad-nav-btn disabled", allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadIcons.back + "'>", ontap: "goBack"},
			{name: "forward", classes: "jihad-nav-btn disabled", allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadIcons.forward + "'>", ontap: "goForward"},
			// Home: immediately right of forward, goes to the page set in Preferences
			// (enyo.jihadChrome.loadHome(), default https://lite.duckduckgo.com/lite/).
			// Never disabled — unlike back/forward it does not depend on page history.
			{name: "home",    classes: "jihad-nav-btn", allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadIcons.home + "'>", ontap: "goHome"},
			// Address field with the reload/stop control INSIDE it (Enyo-parity).
			{kind: "mochi.InputDecorator", name: "addressBox", classes: "jihad-address-box", fit: true, components: [
				// The padlock: shown on a page that came over TLS; a tap says whose
				// certificate it was served with (showPageCertificate).
				{name: "lock", classes: "jihad-inline-btn jihad-lock-btn", showing: false, allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadInlineIcons.lock + "'>", ontap: "showPageCertificate", onclick: "notTheFieldsLabel"},
				// T-683 (cavekit-login-autofill.md R1): the key, while a login of this card's page is offered for saving
				{name: "loginKey", classes: "jihad-inline-btn jihad-key-btn", showing: false, allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadInlineIcons.key + "'>", ontap: "loginKeyTapped", onclick: "notTheFieldsLabel"},
				{kind: "mochi.Input", name: "address", classes: "jihad-address", placeholder: "Search or type a URL", onchange: "addressEntered", onkeydown: "addressKeydown",
					// A tap selects the whole address, as Enyo's selectAllOnFocus and Mojo's focusSelectMode
					// do: the system's Cut/Copy bubble has no Select All (the owner, 2026-10-12).
					selectOnFocus: true, attributes: {autocapitalize: "off", autocorrect: "off", spellcheck: "false", type: "url"}},
				{name: "reloadStop", classes: "jihad-inline-btn", allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadInlineIcons.reload + "'>", ontap: "reloadOrStop", onclick: "notTheFieldsLabel"}
			]},
			{name: "share",     classes: "jihad-nav-btn", allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadIcons.share + "'>", ontap: "doShare"},
			{name: "newtab",    classes: "jihad-nav-btn", allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadIcons.newtab + "'>", ontap: "doNewCard"},
			{name: "bookmarks", classes: "jihad-nav-btn", allowHtml: true, content: "<img class=jihad-nav-img src='" + enyo.JihadIcons.bookmarks + "'>", ontap: "doBookmarks"}
		]},
		// Load progress; shown only during navigation.
		{kind: "mochi.ProgressBar", name: "progress", classes: "jihad-progress", progress: 0, showing: false},
		// Find on page: a row of its own below the toolbar, the page beneath it shrinking while it shows, so no match it
		// reports is under it (cavekit-find-on-page.md R1; it was an overlay on the page's top until T-676).
		{kind: "JihadFindBar", name: "findBar", onFind: "findRequested", onClose: "findClosed"},
		// Rendered web content: the NPAPI-bound Enyo 2 WebView (JihadWebView.js).
		{kind: "JihadWebView", name: "view", fit: true, classes: "jihad-view",
			onLoadStarted:     "loadStarted",
			onLoadProgress:    "loadProgress",
			onLoadStopped:     "loadStopped",
			onLoadFailed:      "loadFailed",
			onPageInfoChanged: "pageInfoChanged",
			// Engine-created page (link with target / window.open) -> its own card.
			onNewPage:         "newPageRequested",
			// Engine-driven JS dialogs (T-053): presented by JihadDialogs.
			onDialogAlert:        "showAlertDialog",
			onDialogConfirm:      "showConfirmDialog",
			onDialogPrompt:       "showPromptDialog",
			onDialogSSLConfirm:   "showSSLDialog",
			onDialogUserPassword: "showLoginDialog",
			// Engine <select> dropdown -> the card-side list (Atlas model).
			onOpenSelect:         "showSelectPopup",
			// A download the page started: the engine saves it and reports here.
			onDownloadStart:      "engineDownloadStart",
			onDownloadProgress:   "engineDownloadProgress",
			onDownloadFinished:   "engineDownloadFinished",
			onDownloadError:      "engineDownloadError",
			// A finger held on a link or an image -> the long-press menu.
			onHold:               "showHoldMenu",
			onPageHold:           "pageHoldPending",
			onPageTap:            "pageTapped",
			onLoginOffer:         "loginOfferWord",
			onServerDisconnected: "viewServerGone"
		},
		// T-602 (from the Atlas app's 0.9.6): the screen lock while a video plays — the button at the view's top right;
		// locked, the shield over the view takes every tap, a tap shows "Screen locked", a tap on that asks
		// "Unlock controls?", a second tap unlocks. Gone 3 s after the video stops or when the card leaves the front.
		{name: "lockShield", classes: "jihad-lock-shield", showing: false, ontap: "lockShieldTap", components: [
			{name: "lockNotice", classes: "jihad-lock-notice", showing: false, ontap: "lockNoticeTap", allowHtml: false}
		]},
		{name: "lockButton", classes: "jihad-lock-button", showing: false, ontap: "lockButtonTap", components: [
			{classes: "jihad-lock-shackle"}, {classes: "jihad-lock-body"}
		]},
		// Start page rendered as APP CHROME (not a size-limited WebView data: URL),
		// so the logo is the crisp bundled asset — matches the Enyo variant. Shown
		// over the (idle) WebView until the first navigation; hidden on loadStarted.
		{name: "startPage", classes: "jihad-startpage", components: [
			{tag: "img", name: "spLogo", classes: "jihad-sp-logo", attributes: {src: "icon-256x256.png"}},
			{content: "Jihad Browser", classes: "jihad-sp-title", allowHtml: false},
			{content: "Mochi UI \u2605 Goanna/6.9 UXP/6b18be9", classes: "jihad-sp-sub", allowHtml: false},
			{content: "Type a web address or a search in the bar above, then press Enter.",
				classes: "jihad-sp-hint", allowHtml: false},
			// Same three destinations as the Mojo and Enyo start pages, so all three shells
			// open on the same page. Straight to openUrl — the path the address bar uses.
			{name: "spLinks", classes: "jihad-sp-links"}
		]},
		// T-600 (2026-11-09, from the Atlas app's 0.9.6): the card's own page for a load that failed, over the view
		// (the view is a plugin node: hiding it would tear the adapter instance down) — the cause in plain words, the
		// address, Try Again, the Wi-Fi settings where the network is the cause. Shown by loadFailed, gone when a
		// load ends without an error (loadStopped).
		{name: "loadError", classes: "jihad-load-error", showing: false, components: [
			{classes: "jihad-load-error-box", components: [
				{content: "This page could not be loaded", classes: "jihad-load-error-title", allowHtml: false},
				{name: "leMessage", classes: "jihad-load-error-message", allowHtml: false},
				{name: "leHint", classes: "jihad-load-error-hint", allowHtml: false},
				{name: "leAddress", classes: "jihad-load-error-address", allowHtml: false},
				{classes: "jihad-load-error-buttons", components: [
					{name: "leRetry", classes: "jihad-btn", content: "Try Again", ontap: "loadErrorRetry"},
					{name: "leSettings", classes: "jihad-btn jihad-btn-alt", content: "Wi-Fi Settings", showing: false, ontap: "loadErrorSettings"}
				]}
			]}
		]},
		// The drop-down menus, one overlay rebuilt per menu (openMenuWith). The SAME menus in
		// all three shells, laid out as Atlas and the Enyo shell lay them out (owner,
		// 2026-10-06: "the upper right menu has the same options on all 3 variants"):
		//   share button    Add Bookmark · Share Link · Add to Launcher      (APP_MENUS.share)
		//   bookmarks button Bookmarks · History · Downloads                 (APP_MENUS.library)
		//   the app menu    Find on Page · Reader View · Desktop Site · Settings · Print   (APP_MENUS.app;
		//                   the two page entries on http(s) pages only — T-642 / T-645, menuRows)
		// with New Card its own button. Settings is the engine's about:preferences, the surface
		// the three shells share (the card's own panel was merged into it, 2026-10-05).
		{name: "menuPopup", classes: "jihad-menu-overlay", showing: false, ontap: "closeMenu", components: [
			{name: "menuBox", classes: "jihad-menu-box", components: [
				{name: "menuItems"}
			]}
		]},
		// Parity views (full-card overlays, hidden until opened).
		{kind: "JihadBookmarkList", name: "bookmarkList",
			onSelectItem: "navigateTo", onAddBookmark: "addCurrentBookmark", onDeleteBookmark: "bookmarkDeleted", onClose: "panelClosed"},
		{kind: "JihadHistoryList", name: "historyList",
			onSelectItem: "navigateTo", onClearHistory: "clearHistory", onClose: "panelClosed"},
		{kind: "JihadDownloadList", name: "downloadList",
			onOpenItem: "openDownload", onCancelItem: "cancelDownload", onRetryItem: "retryDownload",
			onClearAll: "clearDownloads", onClose: "panelClosed"},
		// Engine <select> popup (msgPopupMenuShow -> JihadWebView.onOpenSelect):
		// the same overlay idiom as menuPopup (mochi.Popup crashes on this engine).
		// Items are built per-popup in showSelectPopup; the box is anchored under
		// the tapped <select> from the daemon's rect (Jihad-additive JSON key).
		{name: "selectPopup", classes: "jihad-menu-overlay", showing: false,
			ontap: "selectPopupDismiss", components: [
			{name: "selectBox", classes: "jihad-menu-box jihad-select-box"}
		]},
		// Action sheet: one overlay for the share entries and for the long-press menu. The
		// rows are built per use in openSheet; a tap outside a row, or Cancel, closes it.
		{name: "sheet", classes: "jihad-modal-overlay", showing: false, ontap: "sheetDismiss", components: [
			{name: "sheetBox", classes: "jihad-dialog-box jihad-sheet", components: [
				{name: "sheetTitle", classes: "jihad-dialog-title"},
				{name: "sheetSub", classes: "jihad-sheet-sub"},
				{name: "sheetItems", classes: "jihad-sheet-items"},
				{classes: "jihad-dialog-buttons", components: [
					{classes: "jihad-btn jihad-btn-alt", content: "Cancel", ontap: "sheetDismiss"}
				]}
			]}
		]},
		// T-683: the offer to save a login, under the address bar by the key. No overlay: the page under it scrolls and
		// takes its links, and a tap on the page closes it with the key left standing (pageTapped).
		{name: "loginSheet", classes: "jihad-dialog-box jihad-login-sheet", showing: false, components: [
			{name: "loginSheetTitle", classes: "jihad-dialog-title"},
			{name: "loginSheetSite", classes: "jihad-dialog-message jihad-login-sheet-site"},
			{classes: "jihad-login-sheet-buttons", components: [
				{name: "loginSave", classes: "jihad-btn", ontap: "loginSheetSave"},
				{classes: "jihad-btn jihad-btn-alt", content: "Never for this site", ontap: "loginSheetNever"},
				{classes: "jihad-btn jihad-btn-alt", content: "Not now", ontap: "loginSheetLater"}
			]}
		]},
		// Print: printers the daemon finds, and the job's progress (JihadPrintDialog.js).
		{kind: "JihadPrintDialog", name: "printDialog", onFindPrinters: "printFind", onPrintPage: "printPage"},
		// Engine-driven dialog set (alert / confirm / prompt / auth / SSL).
		{kind: "JihadDialogs", name: "dialogs", onDialogAnswer: "answerDialog"},
		// Generic info dialog (page/engine errors, Share placeholder).
		{name: "dialog", classes: "jihad-modal-overlay", showing: false, components: [
			{classes: "jihad-dialog-box", components: [
				{name: "dialogTitle",   classes: "jihad-dialog-title"},
				{name: "dialogMessage", classes: "jihad-dialog-message"},
				{classes: "jihad-dialog-buttons", components: [
					{classes: "jihad-btn", ontap: "closeDialog", content: "OK"}
				]}
			]}
		]}
	],

	// Dev-loop boot marker: "@DEV@" is replaced with a per-push stamp by
	// build/webos-oe/push-card-js.sh; a stale WebAppMgr JS cache shows the old stamp.
	jihadBuildStamp: "@DEV@",

	// --- init + launch parameters -------------------------------------------
	create: function() {
		this.inherited(arguments);
		enyo.log("[JIHAD-BOOT] stamp=" + this.jihadBuildStamp);
		//* A card the ENGINE asked for (window.open -> createPage) has to CONNECT carrying its
		//* page identifier, and the view connects as soon as it renders — before rendered()
		//* gets to applyLaunchParams. Hand the identifier over now, while nothing is connected.
		//* Measured 2026-10-01: without this the new card connected with no identifier, the
		//* daemon had no way to tell it from an ordinary card, and it came up empty.
		var early = this.readLaunchParams();
		if (early && early.webviewId) { this.$.view.setIdentifier(early.webviewId); }
		this.buildStartLinks();
		//* After the toolbar has actually been laid out, not during create().
		enyo.job("jihadUrlGeom", enyo.bind(this, "logUrlGeometry"), 2500);
		//* Download records rendered by the DownloadList view: the engine's own (a page
		//* started them; kept across launches in the card's store) and the download
		//* manager's (files this card asked the system to fetch).
		this.downloads = [];
		this.engineDownloads = this.loadEngineDownloads();
		//* Latest page title (from the engine), used when saving a bookmark/history.
		this._title = "";
		//* Chrome state initialised here (not lazily in the callbacks) so an engine
		//* callback that arrives out of order can't read an undefined guard: a
		//* loadProgress before loadStarted used to compare against `undefined` and
		//* silently freeze the bar at 0.
		this._lastProgress = 0;
		this._loading = false;
		this._lastSubmit = null;
		//* Exact URL of an inline start-page document the SHELL itself loaded (see
		//* isStartPageUrl below). Null while the start page is app chrome.
		this._startPageDocUrl = null;
		// webOS relaunch (a second launch of the running app, e.g. an external
		// link tap) redelivers launch params. Register best-effort listeners for
		// the platform relaunch events; harmless where they never fire.
		// [device-gated: relaunch delivery is verified on hardware.]
		if (window.PalmSystem) {
			this._relaunchBind = enyo.bind(this, "relaunchHandler");
			if (document.addEventListener) {
				document.addEventListener("webOSRelaunch", this._relaunchBind, false);
			}
			if (window.addEventListener) {
				window.addEventListener("mojo-relaunch", this._relaunchBind, false);
			}
		}
		// The daemon's message subscription, opened before any launch param is applied: a
		// clearCookies from a launch target would otherwise raise its toast before anything
		// was listening.
		this.subscribeNotifications();
		this.subscribeMediaKeys();
		// The lightweight theme ("persona") in force, once at start; changes come on the
		// notification channel as category "theme".
		enyo.jihad.own("getTheme", {}, enyo.bind(this, function(r) { this.applyTheme(r && r.theme ? r.theme : null); }));
		var launch = this.readLaunchParams();
		this.applyLaunchParams(launch);
		// On the START PAGE the address bar is focused so the keyboard is up (all variants).
		// Not when the card was opened ON a page (a link from another app, Open in New Card, a
		// launcher shortcut): there the keyboard came up over the lower half of the page the
		// user had asked for, and stayed until they dismissed it.
		if (!(launch && (launch.target || launch.url || launch.webviewId))) {
			enyo.asyncMethod(this, function() { if (this.$.address && this.$.address.focus) { this.$.address.focus(); } });
		}
	},
	//* Read the initial launch parameters. Enyo 2 does NOT populate the Enyo-1
	//* `enyo.windowParams`; the webOS way is to parse PalmSystem.launchParams
	//* (a JSON string). A card this app opened itself (openCard below) carries its
	//* params in the query string instead — the same form Enyo 1.0's enyo.windows
	//* uses for cross-domain windows and BrowserApp.processQueryString reads — so
	//* merge those in for any key PalmSystem did not supply.
	readLaunchParams: function() {
		var p = null;
		if (window.PalmSystem && window.PalmSystem.launchParams) {
			try {
				p = enyo.json.parse(window.PalmSystem.launchParams);
			} catch (e) {
				p = null;
			}
		}
		if (!p && window.enyo && enyo.windowParams) {
			p = enyo.windowParams;
		}
		p = p || {};
		var q = this.processQueryString();
		for (var k in q) {
			if (p[k] === undefined) {
				p[k] = q[k];
			}
		}
		return p;
	},
	//* Launch params carried in the URL (BrowserApp.processQueryString parity).
	//* Understands the flat `url`/`target`/`webviewId`/`query` form and the
	//* `enyoWindowParams=<json>` envelope openCard writes.
	processQueryString: function() {
		var out = {};
		var q = (window.location && window.location.search) ? window.location.search.slice(1) : "";
		if (!q) {
			return out;
		}
		var args = q.split("&");
		for (var i = 0, a, nv; (a = args[i]); i++) {
			nv = a.split("=");
			if (nv[0]) {
				out[nv[0]] = decodeURIComponent((nv[1] || "").replace(/\+/g, " "));
			}
		}
		if (out.enyoWindowParams) {
			var inner = null;
			try {
				inner = enyo.json.parse(out.enyoWindowParams);
			} catch (e) {
				inner = null;
			}
			delete out.enyoWindowParams;
			if (inner) {
				for (var k in inner) {
					if (out[k] === undefined) {
						out[k] = inner[k];
					}
				}
			}
		}
		if (out.query && out.url === undefined) {
			out.url = this.searchUrl(out.query);
		}
		return out;
	},
	//* Apply launch params, matching app/source/BrowserApp.js: `target` (external
	//* link / new-card launches) takes precedence over `url`; `webviewId` binds
	//* an engine-created card to this view.
	applyLaunchParams: function(p) {
		p = p || {};
		if (p.webviewId) {
			this.$.view.setIdentifier(p.webviewId);
		}
		var url = p.target || p.url;
		// Launched from the icon with no URL: show the Mochi start page so the card
		// presents content instead of a blank/forever-loading view (device: "the
		// mochi app just loads forever and doesn't open"). Only on the FIRST apply
		// (a later relaunch with no URL must not wipe the current page).
		if (url) { this.setUrl(url); }   // else the app-chrome start page overlay stays visible
	},
	relaunchHandler: function() {
		var p = this.readLaunchParams();
		if (p && p["palm-command"] === "open-app-menu") { this.toggleAppMenu(); return true; }
		this.applyLaunchParams(p);
		return true;
	},
	urlChanged: function(inOld) {
		// T-711 review F6: a launch's mailto:, tel: or sms: target opens its app and is never the card's address
		if (this.personalLink(this.url)) {
			var personal = this.url;
			this.url = this._committedUrl || inOld || "";
			this.handOffTyped(personal);
			return;
		}
		if (this.url) {
			this.keyboardAwayFor(this.url);
			this.rememberStartPageDoc(this.url);
			this._pendingUrl = (this.url !== this._committedUrl);
			this.$.view.setUrl(this.url);
			this.$.address.setValue(this.addressTextFor(this.url));
			this.updateLock();
		}
	},

	// --- start-page URL identity (address cosmetics + history hygiene) -------
	// The start page is APP CHROME (the `startPage` overlay above), so while it
	// stands in the shell has no location and the address bar stays EMPTY —
	// exactly what the Enyo 1.0 app does (BrowserApp.startPageShown ->
	// startPage.setUrl("")). Earlier Mochi builds instead loaded the start page
	// INTO the WebView as an inline data: document; the engine then reported that
	// raw data: URL back as the location, so it landed in the address bar (device
	// report 2026-07-19) and in the db8 history kind. `startPageUrl` is the name
	// the engine itself uses for that page (BrowserPageGoanna aliases the internal
	// data: document to "about:jihad"), and `_startPageDocUrl` records the EXACT
	// URL string whenever the SHELL points the view at an inline document.
	//
	// The match is by identity, never by a "starts with data:" guess: a page may
	// legitimately navigate to a data: URL, and aliasing that to "about:jihad"
	// would let a page spoof the address bar.
	//* Canonical name of the start page (the engine's own internal about: page).
	startPageUrl: "about:jihad",
	//* Record `url` as the start-page document if the shell just loaded an inline
	//* one; any other shell navigation clears the association.
	rememberStartPageDoc: function(url) {
		this._startPageDocUrl = (url && url.slice(0, 5) === "data:") ? url : null;
	},
	//* True when `url` is the inline start-page document rather than a location.
	isStartPageUrl: function(url) {
		return Boolean(url) && url === this._startPageDocUrl;
	},
	//* Address-bar text for an engine-reported URL.
	addressTextFor: function(url) {
		if (!url) {
			return "";
		}
		return this.isStartPageUrl(url) ? this.startPageUrl : url;
	},
	//* True for URLs that must never be persisted as a history/bookmark entry:
	//* nothing loaded, the start-page document, or any inline data: document (the
	//* daemon skips global history for these too — an inline document can be
	//* megabytes and is not a revisitable location).
	isTransientUrl: function(url) {
		return !url || this.isStartPageUrl(url) || url.slice(0, 5) === "data:";
	},

	// --- navigation: forwarded verbatim to the frozen adapter contract -------
	// These four are the exact callBrowserAdapter method names the Enyo 1.0 app
	// uses (Browser.js). Do not add or rename (cavekit-ipc-contract R1).
	goBack:     function() { if (!this.$.back.hasClass("disabled")) this.$.view.callBrowserAdapter("goBack"); },
	goForward:  function() { if (!this.$.forward.hasClass("disabled")) this.$.view.callBrowserAdapter("goForward"); },
	goHome:     function() { this.openUrl(enyo.jihadChrome.loadHome()); },
	reloadPage: function() { this.$.view.callBrowserAdapter("reloadPage"); },
	stopLoad:   function() { this.$.view.callBrowserAdapter("stopLoad"); },
	//* Find-in-page: the frozen adapter method. The FindBar UI that calls this
	//* is the T-053 parity port; the method is present now so the app's
	//* callBrowserAdapter set matches the Enyo 1.0 app exactly.
	//* T-674: a second argument, backwards (the IPC's FindString always carried the direction). The engine's answer is
	//* broadcast to every card: this one takes it only while one of its searches is out (findResult).
	find:       function(str, backwards) {
		if (str) { this._findOut = (this._findOut || 0) + 1; }   // a clear (an empty word) has no answer
		this.$.view.callBrowserAdapter("findInPage", backwards ? [str, true] : [str]);
	},
	//* Luna services the Enyo 1.0 app invokes from Preferences (Browser.js). The
	//* Preferences UI is the T-053 port; these are present now so the
	//* This variant's OWN Luna service, matching the Enyo app's method-name set but not its
	//* service NAME: `palm://com.palm.browserServer/` is the stock daemon we coexist with, and
	//* calling it clears the wrong browser (see app/source/Browser.js for the measurement).
	//* Each variant owns `net.riverstonerelay.jihad-browser<variant>`, as it owns its MIME,
	//* YAP socket, upstart job and state dir.
	clearCookies: function() { new PalmServiceBridge().call('palm://net.riverstonerelay.jihadBrowserMochi/clearCookies', '{}'); },
	//* T-601: a Bluetooth headset's media keys (palm://com.palm.keys/media), relayed to the page's media through the
	//* daemon's mediaKey; pageFocused first so the daemon knows which card asks. Subscribed once at startup.
	subscribeMediaKeys: function() {
		if (typeof PalmServiceBridge === "undefined") { return; }
		var self = this, bridge = new PalmServiceBridge();
		this._mediaKeysBridge = bridge;   // referenced, or the native side is collected mid-subscription
		this._mediaKeysCallback = bridge.onservicecallback = function(msg) {   // the function kept too: JihadServices.js, keepCallback
			var r = null;
			try { r = JSON.parse(msg); } catch (e) { r = null; }
			self.gotMediaKey(r);
		};
		bridge.call("palm://com.palm.keys/media/status", JSON.stringify({subscribe: true}));
	},
	gotMediaKey: function(r) {
		if (!r || !r.key || (r.state && r.state !== "down")) { return; }
		this.$.view.callBrowserAdapter("pageFocused", [true]);
		var b = new PalmServiceBridge();
		(this._mediaKeyCalls = this._mediaKeyCalls || []).push(b);   // referenced until it answers
		if (this._mediaKeyCalls.length > 8) { this._mediaKeyCalls.shift(); }
		b.call("palm://net.riverstonerelay.jihadBrowserMochi/mediaKey", JSON.stringify({key: String(r.key)}));
		enyo.log("[T-601] media key " + r.key);
	},
	clearCache:   function() { new PalmServiceBridge().call('palm://net.riverstonerelay.jihadBrowserMochi/clearCache', '{}'); },

	//* The daemon's NON-BLOCKING message channel (cavekit-gre-widgets.md R5). One subscription
	//* on the SAME per-variant service as the two calls above, opened at create() and kept open
	//* for the life of the card (opened again when it fails); each pushed line becomes a transient toast. Nothing is added
	//* to the frozen YAP or callBrowserAdapter surfaces by this — Luna is a separate channel.
	subscribeNotifications: function() {
		enyo.jihad.lunaSubscribe(
			"palm://net.riverstonerelay.jihadBrowserMochi/notifications", {},
			enyo.bind(this, function(resp) {
				// The handshake reply ({"returnValue":true,"subscribed":true}) carries no
				// `text` and is NOT a message — showing it would put an empty toast on screen
				// at every card launch.
				if (!resp || !resp.text) { return; }
				// What the daemon says about printing belongs in the print dialog while it is
				// open. With it closed, a job still running reports by toast; a list of
				// printers nobody is looking at is dropped (it is JSON, not a sentence).
				if (String(resp.category).indexOf("print-") === 0) {
					if (this.$.printDialog.isOpen()) { this.$.printDialog.notification(resp.category, resp.text); return; }
					if (resp.category === "print-printers") { return; }
				}
				// The settings page asking this card to clear a list the card keeps. The
				// request and the sentence to show arrive together.
				if (resp.category === "chrome-clear-bookmarks") { this.clearBookmarks(); }
				if (resp.category === "chrome-clear-history") { this.clearHistory(); }
				// The long-press menu's traffic with the engine: what is under the finger,
				// and where the copied text was put. Neither is a sentence to show.
				if (resp.category === "theme") {
					var t = null;
					try { t = enyo.json.parse(resp.text); } catch (e) { t = null; }
					this.applyTheme(t);
					return;
				}
				// T-599: the page's media started or stopped: the display's timeout held off while it plays (see mediaPlaying)
				if (resp.category === "media-playing") { this.mediaPlaying(resp.text === "1"); return; }
				// T-602: a <video> plays (with sound or without): the screen lock's button, and the hold too
				if (resp.category === "video-playing") { this.videoPlaying(resp.text === "1"); return; }
				// T-695: the page's element went into HTML5 full screen ("1") or left it ("0"): the bars and the status bar
				if (resp.category === "page-fullscreen") { this.pageFullScreen(resp.text === "1"); return; }
				// T-712: a page's mailto:, tel: or sms: address too long to hand to its app (the daemon opened nothing):
				// said by the card in front
				if (resp.category === "link-refused") { if (this._cardInFront !== false) { enyo.jihad.toast("info", "This link is too long to open.", true); } return; }
				// T-720: the test rig's hook (the daemon's inject channel, `cardhook handoff-refuse`, the only source of this
				// category: the engine drops it from its script route, so no page or add-on raises one). The card in front
				// (not one behind, nor one not yet activated) answers its next open of a mailto:, tel: or sms: address as
				// the system answers a refusal (JihadWebView.urlRedirected), once. Kept in memory only, off at every start
				if (resp.category === "test-hook") {
					var behind = this._cardInFront === false || (window.PalmSystem && window.PalmSystem.isActivated === false);
					if (resp.text === "handoff-refuse" && !behind) { this.$.view.refuseNextHandoff(); }
					return;
				}
				// cavekit-find-on-page.md: the count of a search, and Ctrl+F on a keyboard (to the card in front)
				if (resp.category === "find-result") { this.findResult(resp.text); return; }
				if (resp.category === "find-open") { if (this._cardInFront !== false && !this._pageFs) { this.showFindBar(); } return; }   // not over a page in full screen: its bar is hidden there (T-695)
				if (resp.category === "page-hold") { this.pageHold(resp.text); return; }
				if (resp.category === "page-copied") { this.pageCopied(resp.text); return; }
				// What the engine says about a copy or a cut is broadcast to every card;
				// it is shown by the one that asked.
				if (resp.category === "page-copy-empty" && !this.takeCopyAsked()) { return; }
				if ((resp.category === "page-cut" || resp.category === "page-cut-refused") && !this.takeCutAsked()) { return; }
				enyo.jihad.toast(resp.category, resp.text);
			}), true);   // asked for again when it fails: the daemon may be started after the card, or again under it
	},

	// --- address bar --------------------------------------------------------
	// mochi.Input onchange fires on blur/commit; Enter does not blur on its own,
	// so also submit on the Enter keydown (keyCode 13). Both funnel through
	// submitAddress, which de-dupes so an Enter that also blurs won't double-load.
	addressEntered: function(inSender) {
		if (this._blurFromTap) {
			return;
		}
		this.submitAddress();
	},
	addressKeydown: function(inSender, inEvent) {
		var code = inEvent && (inEvent.keyCode || inEvent.which);
		if (code === 13) {
			this.submitAddress();
			if (inSender.hasNode()) {
				inSender.node.blur();
			}
			return true;
		}
	},
	submitAddress: function() {
		var text = this.$.address.getValue();
		if (!text || text === this._lastSubmit) {
			return;
		}
		this._lastSubmit = text;
		this.openUrl(text);
	},
	//* T-711, T-713 (cavekit-email-phone-links.md R4, R6): a mailto:, tel: or sms: address as the system's handoff takes
	//* it, its scheme in small letters and its spaces escaped (the system's list matches "^mailto:" as written); "" for
	//* any other text.
	personalLink: function(text) {
		var v = String(text || "").replace(/^\s+|\s+$/g, "");
		var m = /^(mailto|tel|sms):/i.exec(v);
		return m ? m[1].toLowerCase() + ":" + v.slice(m[0].length).replace(/ /g, "%20") : "";
	},
	//* A typed, pasted, bookmarked or launched mailto:, tel: or sms: address (openUrl, urlChanged) opens its app by the
	//* system's handoff, as a tap on such a link does (JihadWebView.urlRedirected, which says when no app opens it):
	//* never a search, never a page load, never the card's address. The field goes back to the page's address; the
	//* change its blur fires is not a new entry (submitAddress skips the last submitted text, as keyboardAwayFor).
	handOffTyped: function(text) {
		var v = this.personalLink(text);
		if (!v) {
			return false;
		}
		this.$.view.urlRedirected(this.$.view.cleanPersonalLink(v, 8192) || v);   // T-712: cleaned once, here (too long: as written, refused there)
		this.$.address.setValue(this.addressTextFor(this.url));
		this._lastSubmit = this.$.address.getValue();
		return true;
	},
	//* Jihad's own pages open with the keyboard away, so the whole page shows (the owner,
	//* 2026-10-12): the address field gives up the focus when one is opened.
	keyboardAwayFor: function(url) {
		if (/^about:(settings|preferences|personas|addons)(?:[#?]|$)/.test(url || "") && this.$.address.hasNode()) {
			// The field's change event fires on blur: what is typed there is not an address the user
			// asked for, so it must not be submitted (submitAddress skips the last submitted text).
			this._lastSubmit = this.$.address.getValue();
			this.$.address.node.blur();
		}
	},
	openUrl: function(text) {
		if (this.handOffTyped(text)) {   // T-711 review F6: the bar, a bookmark, a history entry, a start-page link
			return;
		}
		var url = this.normalizeUrl(text);
		if (!url) {
			return;
		}
		this.url = url;
		this.keyboardAwayFor(url);
		this.rememberStartPageDoc(url);
		// Until the engine commits it, the page on screen is the previous one: no padlock
		// for the new address (it would be the old page's certificate under it).
		this._pendingUrl = (url !== this._committedUrl);
		this.$.view.setUrl(url);
		this.updateLock();
	},
	//* Turn an address-bar entry into a URL, mirroring app/source/URLSearch.js
	//* (go / looksLikeHost): pass known navigational schemes through untouched
	//* (so about:blank and mailto: are not corrupted), treat a host-looking token
	//* (localhost, host:port, IPv4, host.tld[/path]) as an http:// navigation,
	//* and hand everything else to the default search.
	normalizeUrl: function(text) {
		var v = (text || "").replace(/^\s+|\s+$/g, "");
		if (!v) {
			return v;
		}
		var m = v.match(/^([a-z][a-z0-9+.\-]*):/i);
		if (m) {
			if (this.isNavigableScheme(m[1].toLowerCase())) {
				return v;
			}
			// Unknown / non-navigational scheme (e.g. javascript:) -> search.
			return this.searchUrl(v);
		}
		if (this.looksLikeHost(v)) {
			return "http://" + v;
		}
		return this.searchUrl(v);
	},
	//* Schemes the address bar loads as-is. javascript:/vbscript: are excluded on
	//* purpose (typing them is treated as a search, not an in-page eval).
	isNavigableScheme: function(scheme) {
		switch (scheme) {
			case "http": case "https": case "ftp": case "file":
			case "about": case "mailto": case "tel": case "sms": case "data":
			case "view-source": case "ws": case "wss": case "rtsp":
				return true;
			default:
				return false;
		}
	},
	//* Heuristic from URLSearch.looksLikeHost: does the raw input denote a host
	//* (=> navigate) rather than search terms?
	looksLikeHost: function(text) {
		var v = (text || "").replace(/^\s+|\s+$/g, "");
		if (!v || /\s/.test(v)) {
			return false;
		}
		if (/^localhost(:\d+)?([\/?#].*)?$/i.test(v)) {
			return true;
		}
		if (/^\d{1,3}(\.\d{1,3}){3}(:\d+)?([\/?#].*)?$/.test(v)) {
			return true;
		}
		return /^[a-z0-9]([a-z0-9\-]*[a-z0-9])?(\.[a-z0-9]([a-z0-9\-]*[a-z0-9])?)*\.[a-z]{2,}(:\d+)?([\/?#].*)?$/i.test(v);
	},
	//* The engine chosen in Browser Settings (DuckDuckGo until the user picks another).
	searchUrl: function(text) {
		return enyo.jihad.searchUrlFor(text);
	},

	// --- overflow menu (scaffold) -------------------------------------------
	closeMenu: function() { this.$.menuPopup.hide(); },
	//* The menus (see the menuPopup component). Each row: [label, handler].
	APP_MENUS: {
		app:     {side: "left",  rows: [["Find on Page", "menuFind"], ["Reader View", "menuReader"], ["Desktop Site", "menuDesktopSite"],
		                                ["Settings", "menuSettings"], ["Print", "menuPrint"]]},
		share:   {side: "right", rows: [["Add Bookmark", "menuAddBookmark"], ["Share Link", "menuShareLink"], ["Add to Launcher", "menuAddToLauncher"]]},
		library: {side: "right", rows: [["Bookmarks", "menuBookmarks"], ["History", "menuHistory"], ["Downloads", "menuDownloads"]]}
	},
	//* Open one of APP_MENUS as a drop-down (a scrim + item box; not a mochi.Popup, which
	//* crashes this engine). Tapping the scrim or any item closes it.
	openMenuWith: function(which) {
		var m = this.APP_MENUS[which], i;
		if (!m) { return; }
		this._menuName = which;
		this.$.menuBox.addRemoveClass("jihad-menu-left", m.side === "left");
		this.$.menuItems.destroyClientControls();
		var rows = this.menuRows(m.rows);
		for (i = 0; i < rows.length; i++) {
			this.$.menuItems.createComponent({classes: "jihad-menu-item", content: rows[i][0],
				menuAction: rows[i][1], ontap: "menuPick"}, {owner: this});
		}
		this.$.menuItems.render();
		this.$.menuPopup.show();
	},
	//* A menu's rows as they stand for the page on screen. Reader View and Desktop Site
	//* (T-642 / T-645) are there on an http(s) page only — the reader's entry in the reader
	//* too — and each is named for what a tap does.
	menuRows: function(rows) {
		var st = this.pageToolState(), out = [], i, action;
		for (i = 0; i < rows.length; i++) {
			action = rows[i][1];
			if (action === "menuReader") {
				if (st.reader) { out.push([st.reader === "leave" ? "Leave Reader View" : "Reader View", action]); }
			} else if (action === "menuDesktopSite") {
				if (st.desktop) { out.push([st.desktop === "on" ? "Leave Desktop Site" : "Desktop Site", action]); }
			} else {
				out.push(rows[i]);
			}
		}
		return out;
	},
	menuPick: function(inSender) {
		var action = inSender && inSender.menuAction;
		this.$.menuPopup.hide();
		if (action && this[action]) { this[action](); }
		return true;                       // do not bubble into closeMenu
	},
	//* The system's app menu (the card's name at the top left): webOS relaunches the card
	//* with {"palm-command": "open-app-menu"} — Enyo 1 turns that into enyo.appMenu.toggle;
	//* Enyo 2 does not, so the shell does (relaunchHandler).
	toggleAppMenu: function() {
		if (this.$.menuPopup.getShowing() && this._menuName === "app") { this.$.menuPopup.hide(); return; }
		this.openMenuWith("app");
	},

	// --- WebView (JihadWebView) callbacks -> chrome state -------------------
	hideStartPage: function() { if (this.$.startPage && this.$.startPage.hide) this.$.startPage.hide(); },
	//* What is on screen is an error now, not the site in the address bar: the panel over the view (T-600).
	loadFailed: function(inSender, inEvent) {
		this._loadFailed = true;
		this.updateLock();
		var code = inEvent && typeof inEvent.code === "number" ? inEvent.code : 0;
		this._failedUrl = (inEvent && inEvent.url) || this.url;
		this.showLoadError(code, this._failedUrl);
	},
	//* T-600: the words for the engine's status (an NS_ERROR_* code, negative as the adapter hands it over).
	describeLoadError: function(inCode) {
		var net = function(m, h) { return {message: m, hint: h, settings: "com.palm.app.wifi"}; };
		switch (inCode >>> 0) {
			case 0x804B001E: return net("The server's name could not be found.", "Check the address, or the network connection.");
			case 0x804B000D: return net("The server refused the connection.", "The site may be down, or a port in the address is wrong.");
			case 0x804B000E: return net("The server took too long to answer.", "Try again in a moment, or check the network connection.");
			case 0x804B0014: case 0x804B0047: return net("The connection was interrupted.", "Try again; if it keeps happening, check the network connection.");
			case 0x804B0010: return net("This device is offline.", "Turn Wi-Fi on, then try again.");
			case 0x804B0048: return net("The proxy refused the connection.", "Check the proxy in the network settings.");
			case 0x804B0012: return {message: "This kind of address is not understood.", hint: "Only web addresses (http, https) open here.", settings: null};
			case 0x80520012: return {message: "The file does not exist.", hint: "", settings: null};
			case 0x804B0013: return {message: "The address is not valid.", hint: "Check it for a typing mistake.", settings: null};
		}
		return {message: "The page could not be loaded.", hint: "Try again; if it keeps happening, check the network connection.", settings: "com.palm.app.wifi"};
	},
	showLoadError: function(inCode, inUrl) {
		var d = this.describeLoadError(inCode);
		this.$.leMessage.setContent(d.message);
		this.$.leHint.setContent(d.hint);
		this.$.leAddress.setContent(String(inUrl || ""));
		this._leSettingsApp = d.settings;
		this.$.leSettings.setShowing(!!d.settings);
		this.$.leRetry.setContent("Try Again"); this._leRetrying = false;
		this.$.loadError.show();
	},
	hideLoadError: function() { if (this.$.loadError.showing) { this.$.loadError.hide(); } },
	loadErrorRetry: function() {
		if (this._leRetrying) { return; }
		this.$.leRetry.setContent("Trying\u2026"); this._leRetrying = true;
		// the view's load(), not openUrl: the failed address is what the view's url property already holds, and its
		// published setter does nothing for an unchanged value (the button stayed on "Trying…"; found 2026-11-09)
		if (this._failedUrl) {
			this.url = this._failedUrl; this._pendingUrl = true; this.updateLock();
			this.$.view.load(this._failedUrl);
		} else { this.reloadPage(); }
	},
	loadErrorSettings: function() {
		if (!this._leSettingsApp || typeof PalmServiceBridge === "undefined") { return; }
		new PalmServiceBridge().call("palm://com.palm.applicationManager/launch", JSON.stringify({id: this._leSettingsApp}));
	},
	loadStarted: function() {
		// T-695: a load (a new page, or this one again) while the page's full screen was on: the bars come back, so they can
		// never stay hidden over a page that is not in full screen
		this.setPageFullScreen(false, "a page load started");
		// R5: a new page is not searched with the old word
		if (this.$.findBar.showing) { this.$.findBar.close(); }
		this._loadFailed = false;
		this.updateLock();
		this.hideStartPage();
		this._lastProgress = 0;
		this.$.progress.setProgress(0);
		this.$.progress.setShowing(true);
		this.setStopVisible(true);
	},
	loadProgress: function(inSender, inEvent) {
		var p = (inEvent && typeof inEvent.progress === "number") ? inEvent.progress : 0;
		if (p >= this._lastProgress) {
			this.$.progress.setProgress(p);
			this._lastProgress = p;
		}
	},
	loadStopped: function() {
		this.$.progress.setShowing(false);
		this.$.progress.setProgress(0);
		this.setStopVisible(false);
		if (!this._loadFailed) { this.hideLoadError(); }   // T-600: a load that ended well takes the view back
		// Record the visit in the Jihad history kind (BrowserApp.pageLoadStopped
		// parity): drop any prior row for this URL, then insert the fresh one.
		this.updateHistory(this._title, this.url);
	},
	//* Page info from the engine: {title, url, canGoBack, canGoForward}. Reflect
	//* the URL in the address bar and the history state on the nav buttons. A new
	//* address entry clears the de-dupe guard so the same URL can be retyped.
	pageInfoChanged: function(inSender, inEvent) {
		// The settings page publishes an edit by rewriting its own fragment; this is where
		// the card learns about it (cavekit-preferences-ui.md R5).
		if (inEvent && inEvent.url && enyo.jihadChrome.adoptFromUrl(inEvent.url)) {
			this.buildStartLinks();
		}
		if (!inEvent) {
			return;
		}
		if (inEvent.url) {
			this.url = inEvent.url;
			this._committedUrl = inEvent.url;
			this._pendingUrl = false;
			// The start-page document has no location to show (see addressTextFor).
			this.$.address.setValue(this.addressTextFor(inEvent.url));
			this._lastSubmit = null;
		}
		if (typeof inEvent.title === "string" && inEvent.title) {
			this._title = inEvent.title;
		}
		this.updateLock();
		if (typeof inEvent.canGoBack === "boolean") {
			this._canGoBack = inEvent.canGoBack;
			this.$.back.addRemoveClass("disabled", !inEvent.canGoBack);
		}
		if (typeof inEvent.canGoForward === "boolean") {
			this._canGoForward = inEvent.canGoForward;
			this.$.forward.addRemoveClass("disabled", !inEvent.canGoForward);
		}
	},
	//* One-shot geometry probe: does the field's TEXT area actually stop before the glyph?
	//* A screenshot cannot answer this (and the card WebKit silently drops unprefixed rules),
	//* so log the real numbers — the lesson from the Mojo toolbar overflow.
	logUrlGeometry: function() {
		try {
			var box = this.$.addressBox.hasNode(), btn = this.$.reloadStop.hasNode();
			var inp = box && box.getElementsByTagName ? box.getElementsByTagName("input")[0] : null;
			if (!inp || !btn) { enyo.log("[JIHAD-URLGEOM] input or glyph not found"); return; }
			var ir = inp.getBoundingClientRect(), br = btn.getBoundingClientRect();
			var pad = 0;
			if (window.getComputedStyle) pad = parseFloat(window.getComputedStyle(inp).paddingRight) || 0;
			enyo.log("[JIHAD-URLGEOM] input.right=" + Math.round(ir.right) +
			         " padRight=" + pad +
			         " textEdge=" + Math.round(ir.right - pad) +
			         " glyph.left=" + Math.round(br.left) +
			         " overlap=" + Math.round((ir.right - pad) - br.left));
		} catch (e) { enyo.log("[JIHAD-URLGEOM] " + e); }
	},
	//* The padlock is there when the page on screen has an https address, the engine has
	//* committed that address (not merely been asked for it), and its load did not fail (a
	//* failed load shows the engine's error page under that address).
	// T-683 (cavekit-login-autofill.md R1): the daemon's word on this card's offer to save a login. "save" or "update":
	// the key shows and the sheet opens by itself once (with the card in front: else when it comes there); the same word
	// again (said again at pageFocused) is the same offer. "none": the key and the sheet go.
	// The daemon went away (it ended, or it restarted): the offer it held went with it (cavekit-login-autofill.md R1),
	// so the key and the sheet go now. A new daemon holds no offer and would never say "none" for one it never had.
	viewServerGone: function() {
		this.loginOfferWord(this, {word: "none"});
		// T-695: a daemon gone cannot say "0" for the page's full screen it had: the bars come back now
		this.setPageFullScreen(false, "the daemon went away");
	},
	loginOfferWord: function(inSender, inEvent) {
		var w = inEvent && inEvent.word;
		if (w === "none") {
			this._loginOffer = ""; this._loginSheetShown = false;
			this.$.loginKey.setShowing(false); this.$.addressBox.addRemoveClass("jihad-keyed", false);
			this.$.loginSheet.hide();
			return true;
		}
		if (w === this._loginOffer) { return true; }
		this._loginOffer = w; this._loginSheetShown = false;
		this.$.loginKey.setShowing(true); this.$.addressBox.addRemoveClass("jihad-keyed", true);
		this.openLoginSheetOnce();
		return true;
	},
	openLoginSheetOnce: function() {
		if (!this._loginOffer || this._loginSheetShown || this._cardInFront === false) { return; }
		this._loginSheetShown = true;
		this.openLoginSheet();
	},
	loginKeyTapped: function() {
		if (this._loginOffer) { this.openLoginSheet(); }
		return true;
	},
	openLoginSheet: function() {
		var update = this._loginOffer === "update";
		// the site the sheet names is the card's own address (the daemon holds an offer only while the card is on its site)
		var m = /^[a-z][a-z0-9+.-]*:\/\/([^\/?#:]+)/i.exec(this.url || "");
		this.$.loginSheetTitle.setContent(update ? "Update the saved password?" : "Save this login?");
		this.$.loginSheetSite.setContent(m ? m[1] : "");
		this.$.loginSave.setContent(update ? "Update" : "Save");
		this.$.loginSheet.show();
	},
	loginSheetSave: function() { this.answerLoginOffer(0); return true; },
	loginSheetNever: function() { this.answerLoginOffer(1); return true; },
	loginSheetLater: function() { this.answerLoginOffer(2); return true; },
	//* 0 Save, 1 Never for this site, 2 Not now (the daemon's popupMenuSelect routing). Save and Never are answered by the
	//* daemon's "none": the key goes then, not before, so a save that fails keeps it.
	answerLoginOffer: function(i) {
		this.$.loginSheet.hide();
		if (this._loginOffer) { this.$.view.callBrowserAdapter("selectPopupMenuItem", ["jihad-login-offer", i]); }
	},
	updateLock: function() {
		var secure = !this._loadFailed && !this._pendingUrl && /^https:\/\//i.test(this.url || "");
		this.$.lock.setShowing(secure);
		this.$.addressBox.addRemoveClass("jihad-secure", secure);
	},
	//* Paint the lightweight theme ("persona") on the toolbar, or take it off (null): the header
	//* image anchored top right behind the bar, accentcolor where it does not reach, textcolor
	//* on the text — as Firefox 52 / Pale Moon / Basilisk drew one. The image is the file the
	//* engine persisted in the profile (inside this app's directory, so the card may load it),
	//* or the site's URL until then. Colours are kept to CSS colour syntax.
	applyTheme: function(theme) {
		var node = this.$.actionBar.hasNode();
		if (!node) { this._pendingTheme = theme; return; }
		// The nav glyphs are inline <img>s (JihadIcons data URIs). A theme with a dark text colour
		// gets the ink set (JihadIconsDark), as Firefox/Pale Moon/Basilisk switch icon sets on the
		// theme's text colour; the button boxes go translucent so the header shows through. The
		// original src is kept on each img to put back.
		var imgs = node.querySelectorAll("img.jihad-nav-img"), btns = node.querySelectorAll(".jihad-nav-btn"), i, k;
		if (!this._darkGlyph) {
			this._darkGlyph = {};
			for (k in enyo.JihadIcons) { if (enyo.JihadIconsDark[k]) { this._darkGlyph[enyo.JihadIcons[k]] = enyo.JihadIconsDark[k]; } }
		}
		this.applyThemeColors(theme);
		if (!theme || typeof theme !== "object") {
			node.style.background = ""; node.style.color = "";
			for (i = 0; i < imgs.length; i++) {
				if (imgs[i].getAttribute("data-jihad-src")) { imgs[i].src = imgs[i].getAttribute("data-jihad-src"); }
			}
			for (i = 0; i < btns.length; i++) { btns[i].style.background = ""; btns[i].style.borderColor = ""; }
			return;
		}
		var color = function(c) { return (typeof c === "string" && /^[#a-zA-Z0-9(),.%\s-]{1,40}$/.test(c)) ? c : ""; };
		var url = function(u) { return (typeof u === "string" && /^(https?:\/\/|file:\/\/\/)[^\s"'()]+$/.test(u)) ? u : ""; };
		var text = color(theme.textcolor);
		var bg = this.themeBackground(theme, url, color);
		node.style.background = "";
		node.style.backgroundColor = bg.color;
		node.style.backgroundImage = bg.image;
		node.style.backgroundPosition = bg.position;
		node.style.backgroundRepeat = bg.repeat;
		node.style.backgroundSize = bg.size;
		node.style.color = text;
		// The glyph set follows the theme's own icon colour when it names one (R3), else its text colour.
		var ink = enyo.jihad.isDarkColor(color(theme.colors && theme.colors.icons) || text);
		for (i = 0; i < imgs.length; i++) {
			var orig = imgs[i].getAttribute("data-jihad-src") || imgs[i].getAttribute("src");
			if (!orig) { continue; }
			imgs[i].setAttribute("data-jihad-src", orig);
			imgs[i].src = (ink && this._darkGlyph[orig]) ? this._darkGlyph[orig] : orig;
		}
		for (i = 0; i < btns.length; i++) {
			btns[i].style.background = ink ? "rgba(255,255,255,0.28)" : "rgba(0,0,0,0.22)";
			btns[i].style.borderColor = ink ? "rgba(0,0,0,0.25)" : "rgba(255,255,255,0.25)";
		}
	},
	//* A Persona's other colours (cavekit-persona-formats.md R3): the address field, this card's
	//* menus and sheets, the start page, as one stylesheet — the menus' rows are rebuilt each time
	//* they open, so rules reach them as they appear. No colours (a classic Persona, or none): the
	//* sheet is emptied and every part looks as before. Only CSS colour syntax gets in.
	applyThemeColors: function(theme) {
		var c = (theme && theme.colors && typeof theme.colors === "object") ? theme.colors : {};
		var ok = function(v) { return (typeof v === "string" && /^[#a-zA-Z0-9(),.%\s-]{1,40}$/.test(v)) ? v : ""; };
		var css = [], rule = function(sel, decls) {
			var body = [];
			for (var k in decls) { if (decls[k]) { body.push(k + ": " + decls[k] + " !important"); } }
			if (body.length) { css.push(sel + " { " + body.join("; ") + "; }"); }
		};
		var field = ok(c.toolbar_field);
		rule(".jihad-address-box.mochi-input-decorator", {"background": field, "border-color": ok(c.toolbar_field_border)});
		rule(".jihad-address-box > input, .jihad-address-box input.jihad-address", {"color": ok(c.toolbar_field_text), "font-style": field ? "normal" : ""});
		rule(".jihad-address-box.mochi-input-decorator.mochi-focused", {"background": ok(c.toolbar_field_focus)});
		rule(".jihad-address-box.mochi-focused > input, .jihad-address-box.mochi-focused input.jihad-address", {"color": ok(c.toolbar_field_text_focus)});
		// The lock and reload glyphs in the field are drawn in ink for a white field: on a dark one
		// they sit on a light disc.
		if (field && enyo.jihad.isDarkColor(field)) {
			rule(".jihad-address-box img", {"background": "rgba(255,255,255,0.75)", "border-radius": "50%"});
		}
		var popup = ok(c.popup), popupText = ok(c.popup_text), popupBorder = ok(c.popup_border);
		// (never the long press's sheet, .jihad-hold-menu: Mochi's own look under any Persona, openSheet)
		rule(".jihad-menu-box, .jihad-dialog-box.jihad-sheet:not(.jihad-hold-menu)", {"background": popup, "color": popupText, "border-color": popupBorder});
		rule(".jihad-menu-box .jihad-menu-item, .jihad-sheet:not(.jihad-hold-menu) .jihad-menu-item, .jihad-sheet:not(.jihad-hold-menu) .jihad-dialog-title, " +
			".jihad-sheet:not(.jihad-hold-menu) .jihad-sheet-sub", {"color": popupText, "border-color": popupBorder});
		rule(".jihad-menu-box .jihad-menu-item:active, .jihad-sheet:not(.jihad-hold-menu) .jihad-menu-item:active", {"background": ok(c.popup_highlight), "color": ok(c.popup_highlight_text)});
		rule(".jihad-startpage", {"background": ok(c.ntp_background)});
		rule(".jihad-sp-title, .jihad-sp-sub, .jihad-sp-hint, .jihad-sp-link", {"color": ok(c.ntp_text)});
		var sheet = document.getElementById("jihad-theme-colors");
		if (!sheet) {
			sheet = document.createElement("style");
			sheet.id = "jihad-theme-colors";
			document.getElementsByTagName("head")[0].appendChild(sheet);
		}
		sheet.textContent = css.join("\n");
	},
	//* The bar's background for a Persona, as CSS longhands with one entry per picture, top first:
	//* the header (a wallpaper-sized one fitted to the bar, as the Persona component marks it with
	//* headerFit; one made for a toolbar at its own size, top right as Firefox anchors it, unless
	//* the theme places it), then a layered theme's other pictures (cavekit-persona-formats.md R2),
	//* all over the accent colour. Positions and tilings are Firefox's own words only.
	themeBackground: function(theme, url, color) {
		var POS = /^(left|center|right|top|bottom)( (left|center|right|top|bottom))?$/, REP = /^(no-repeat|repeat|repeat-x|repeat-y)$/;
		var img = [], pos = [], rep = [], size = [], i, u;
		var header = url(theme.headerURL), fit = !!header && theme.headerFit === "cover";
		var stretch = !!header && theme.headerFit === "stretch";   // a colour-only Persona's drawn picture
		if (header) {
			img.push("url(" + header + ")");
			pos.push(fit ? "center center" : (stretch ? "left top" : (POS.test(theme.headerPosition) ? theme.headerPosition : "right top")));
			rep.push(REP.test(theme.headerRepeat) ? theme.headerRepeat : "no-repeat");
			size.push(fit ? "cover" : (stretch ? "100% 100%" : "auto"));
		}
		var layers = (Object.prototype.toString.call(theme.layers) === "[object Array]") ? theme.layers.slice(0, 6) : [];   // parsed in another window: not this one's Array
		for (i = 0; i < layers.length; i++) {
			u = layers[i] && url(layers[i].url);
			if (!u) { continue; }
			img.push("url(" + u + ")");
			pos.push(POS.test(layers[i].position) ? layers[i].position : "right top");
			rep.push(REP.test(layers[i].repeat) ? layers[i].repeat : "no-repeat");
			size.push("auto");
		}
		return {color: color(theme.accentcolor), image: img.length ? img.join(", ") : "none",
			position: pos.join(", "), repeat: rep.join(", "), size: size.join(", ")};
	},
	rendered: function() {
		this.inherited(arguments);
		if (this._pendingTheme !== undefined) { var t = this._pendingTheme; delete this._pendingTheme; this.applyTheme(t); }
		this.listenCtrlF();
		this.listenPageFullScreenBack();
	},
	//* T-695: the back gesture while the page's element is in full screen. This shell takes no back gesture otherwise (the
	//* system's default stands: the card is minimised). webOS hands the gesture to a card as key 27 (Back in the webOS key
	//* table), and both frameworks of the device take its keyup for "back" and keep the card by preventing its default:
	//* Enyo 1's dom/Gesture.js, Mojo's controller_stage.js _keyHandler (Mojo.Controller.isGoBackKey). Here it is the
	//* adapter's goBack, which the daemon takes for "leave the page's full screen" then and does not navigate; nothing
	//* else (no history step, no minimised card). The bars come back with the daemon's "0".
	listenPageFullScreenBack: function() {
		if (this._fsBack) { return; }
		var self = this;
		this._fsBack = function(e) {
			if (!self._pageFs || !e || e.type !== "keyup" || e.keyCode !== 27) { return; }
			// a sheet, a menu or a dialog of the card's open over the page keeps its own back (the review's F5)
			var open = document.querySelectorAll(".jihad-menu-overlay, .jihad-modal-overlay, .jihad-dialog-box");
			for (var i = 0; i < open.length; i++) { if (open[i].offsetParent !== null) { return; } }
			e.preventDefault();
			e.stopPropagation();
			self.$.view.callBrowserAdapter("goBack");
			enyo.log("[T-695] back gesture in the page's full screen: goBack sent to leave it, the card stays");
		};
		document.addEventListener("keyup", this._fsBack, true);
	},
	//* T-695 (cavekit-youtube-acceleration.md R1, "plays full screen"): the page's full screen began or ended. The
	//* notification goes to every card of this browser and names none: a "1" is taken by the card in front (the one the
	//* finger was on), a "0" by any card whose page's full screen is on, so no card is left with its bars hidden.
	pageFullScreen: function(inOn) {
		var behind = this._cardInFront === false || (window.PalmSystem && window.PalmSystem.isActivated === false);
		if (inOn && behind) {
			if (!this._pageFs) { enyo.log("[T-695] page-fullscreen 1 not taken: the card is behind"); }
			return;
		}
		this.setPageFullScreen(inOn, inOn ? "the page entered it" : "the page left it");
	},
	//* The element fills the view by itself; here the toolbar, the progress bar and the find bar leave (JihadBrowser.css
	//* .jihad-page-fs: their own showing state is not touched, so the find bar comes back with its word and its count), the
	//* view is laid out again to take the whole card, and the system is asked for a full-screen card (the status bar hidden,
	//* this window only). Out, both come back as they were: a system full screen the card already had is left on. A load
	//* start and the daemon going away put it back too.
	setPageFullScreen: function(inOn, inWhy) {
		var on = !!inOn;
		if (on === !!this._pageFs) { return; }
		this._pageFs = on;
		if (on) { this._systemFullScreenBefore = !!this._systemFullScreen; }
		if (!this._systemFullScreenBefore) { this.setSystemFullScreen(on); }
		this.addRemoveClass("jihad-page-fs", on);
		this.resize();   // the view takes the bars' rows (or gives them back) and tells the adapter its new size
		enyo.log("[T-695] page full screen " + (on ? "on" : "off") + " (" + inWhy + "): bars " + (on ? "hidden" : "back") +
			", system full screen " + (this._systemFullScreen ? "on" : "off"));
	},
	//* The card's system full screen. Mochi has no call of its own for it: this is the card's PalmSystem.enableFullScreenMode,
	//* the one Enyo 1's enyo.setFullScreen and Mojo's enableFullScreenMode both hand over to. Remembered so the page's
	//* full screen can put it back as it was.
	setSystemFullScreen: function(inOn) {
		this._systemFullScreen = !!inOn;
		if (window.PalmSystem && window.PalmSystem.enableFullScreenMode) {
			window.PalmSystem.enableFullScreenMode(this._systemFullScreen);
		}
	},
	//* cavekit-find-on-page.md R1: Ctrl+F on a hardware keyboard while its keys come to the card (a card just opened: no
	//* field has them, nor the page). Keys aimed at the page's plugin are the daemon's to judge: its keyDown sends
	//* "find-open", or the page keeps the key.
	listenCtrlF: function() {
		if (this._ctrlF) { return; }
		var self = this;
		this._ctrlF = function(e) {
			if (!e) { return; }
			// ctrlKey, not a Ctrl seen going down: a release made in another card left that held (Codex review 2026-11-19)
			if (e.type !== "keydown" || !e.ctrlKey || e.altKey || e.metaKey) { return; }
			if (e.keyCode !== 70 && e.charCode !== 6) { return; }
			var t = e.target && e.target.tagName;
			if (t === "OBJECT" || t === "EMBED") { return; }
			e.preventDefault();
			self.showFindBar();
		};
		document.addEventListener("keydown", this._ctrlF, true);
	},
	//* The padlock was tapped: ask this browser's own daemon whose certificate the page was
	//* served with (it answers this variant's own card only). markActive first — the
	//* question goes over Luna, which cannot say which card is asking.
	showPageCertificate: function() {
		var self = this;
		this.$.view.markActive();
		enyo.jihad.own("pageCertificate", {}, function(r) {
			var text = (r && r.returnValue && r.secure) ? self.$.dialogs.certText(r) : "";
			var c = r && r.connection, bits = [];
			if (!text) {
				self.openDialog("Certificate", "No certificate information is available for this page.");
				return;
			}
			if (c) {
				if (c.protocol) { bits.push(String(c.protocol)); }
				if (c.cipher) { bits.push(String(c.cipher)); }
				if (c.keyLength) { bits.push(c.keyLength + "-bit keys"); }
			}
			if (bits.length) { text += "\nConnection: " + bits.join(", "); }
			// Whether the certificate was believed, and whether the page counts as secure.
			if (r.overridden || r.untrusted || r.mismatch || r.badTime) {
				text += "\n" + (r.mismatch ? "This certificate was issued for a different site." :
					r.badTime ? "This certificate is not valid at this time." :
					"This certificate could not be verified.") + (r.overridden ? " You chose to trust it." : "");
			}
			if (r.broken) { text += "\nThis page is not fully secure: part of it, or the connection itself, is not protected."; }
			self.openDialog("Certificate", text);
		});
		return true;
	},
	//* Swap the reload/stop affordance during a load.
	setStopVisible: function(loading) {
		this._loading = loading;
		this.$.reloadStop.setContent("<img class=jihad-nav-img src='" + (loading ? enyo.JihadInlineIcons.stop : enyo.JihadInlineIcons.reload) + "'>");
	},
	reloadOrStop: function() {
		if (this._loading) { this.$.view.callBrowserAdapter("stopLoad"); }
		else { this.$.view.callBrowserAdapter("reloadPage"); }
	},
	//* The address box is a <label> (mochi.InputDecorator's tag): a click on anything inside a label goes on to
	//* the field it holds, so a tap on reload or on the padlock focused the address field, selected the address
	//* and raised the keyboard (2026-11-24, docs/rounds/t580-2026-11-24/crash/kept/mochi-flash-crash-held_.jpg).
	//* The buttons inside the box are not the field's label: their click ends with them. The tap itself is
	//* Enyo's own, made at the finger's lift, and is not this event.
	notTheFieldsLabel: function(inSender, inEvent) {
		if (inEvent && inEvent.preventDefault) { inEvent.preventDefault(); }
		return true;
	},
	//* New card (Enyo-parity "new tab"). Enyo 2 has NO `enyo.windows` — that is an
	//* Enyo 1.0 / webOS-framework API, so the previous `enyo.windows.openWindow`
	//* call was a silent no-op in this bundled Enyo-2 app. Open the card the way
	//* enyo.windows' own agent does (windows/agent.js): window.open with the webOS
	//* `attributes=` window descriptor. Params ride in the query string, which
	//* readLaunchParams/processQueryString read back. [device-gated]
	openCard: function(params) {
		var url = "index.html";
		if (params) {
			url += "?enyoWindowParams=" + encodeURIComponent(enyo.json.stringify(params));
		}
		if (window.enyo && enyo.windows && enyo.windows.openWindow) {
			return enyo.windows.openWindow("index.html", null, params || null);
		}
		if (window.open) {
			return window.open(url, "", 'attributes={"window":"card"}');
		}
	},
	doNewCard: function() { this.openCard(null); },
	//* The engine created a page for us (target=_blank / window.open): bind it to a
	//* new card by identifier, exactly as Browser.openNewCardWithIdentifier does.
	newPageRequested: function(inSender, inEvent) {
		var id = inEvent && inEvent.identifier;
		if (id) { this.openCard({webviewId: id}); }
	},
	//* Toolbar share button: the share entries for the page on screen.
	doShare: function() {
		if (this.isTransientUrl(this.url)) {
			this.openDialog("Share", "Open a page first: there is nothing to share on the start page.");
			return;
		}
		this.openMenuWith("share");
	},

	// --- action sheet (share entries, long-press menu) -----------------------
	//* Show `items` ([{label, action}]) under a title; a tapped row closes the sheet and
	//* calls this[action](ctx). `ctx` is whatever the rows act on (a page, a link, an image).
	//* `hold`: the sheet is a long press's menu (a link's, an image's, an email or phone link's, the page's own), in
	//* Mochi's own look: a worn Persona colours the bar and not this menu (cavekit-image-menu.md R1,
	//* cavekit-email-phone-links.md R1). The Persona's sheet rules (applyThemeColors) pass .jihad-hold-menu by; the
	//* share sheets keep them.
	openSheet: function(title, sub, items, ctx, hold) {
		this._sheetCtx = ctx || {};
		this.$.sheetBox.addRemoveClass("jihad-hold-menu", !!hold);
		this.$.sheetTitle.setContent(title || "");
		this.$.sheetSub.setContent(sub || "");
		this.$.sheetSub.setShowing(Boolean(sub));
		this.$.sheetItems.destroyClientControls();
		for (var i = 0; i < items.length; i++) {
			this.$.sheetItems.createComponent({
				classes: "jihad-menu-item", content: items[i].label, allowHtml: false,
				sheetAction: items[i].action, ontap: "sheetPick"
			}, {owner: this});
		}
		this.$.sheet.setShowing(true);
		this.$.sheetItems.render();
		this._sheetAt = Date.now();
		enyo.log("[hold] sheet opened, " + items.length + " entries");
	},
	sheetDismiss: function() {
		enyo.log("[hold] sheet dismissed " + (Date.now() - (this._sheetAt || 0)) + " ms after it opened");
		this.$.sheet.setShowing(false);
		return true;
	},
	sheetPick: function(inSender) {
		var action = inSender && inSender.sheetAction, ctx = this._sheetCtx;
		this.$.sheet.setShowing(false);
		if (action && this[action]) { this[action](ctx); }
		return true;                       // do not bubble into sheetDismiss
	},

	// --- share (ShareLinkDialog.js parity) + Add to Launcher ------------------
	openShareSheet: function(page) {
		this.openSheet("Share", page.url, [
			{label: "Email",           action: "shareByEmail"},
			{label: "Text Message",    action: "shareByMessage"},
			{label: "Copy Address",    action: "shareCopy"},
			{label: "Add to Launcher", action: "shareAddToLauncher"}
		], page);
	},
	htmlEscape: function(s) {
		return String(s).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");
	},
	shareByEmail: function(page) {
		// The email app takes HTML body text, so the title and address ARE escaped here.
		enyo.jihad.launch({id: "com.palm.app.email", params: {
			summary: "Check out this web page...",
			text: "Here's a website I think you'll like: <a href=\"" + this.htmlEscape(page.url) + "\">" +
				this.htmlEscape(page.title || page.url) + "</a>"
		}}, enyo.bind(this, "shareLaunched", "Email"));
	},
	shareByMessage: function(page) {
		enyo.jihad.launch({id: "com.palm.app.messaging", params: {
			compose: {messageText: "Check out this web page: " + page.url}
		}}, enyo.bind(this, "shareLaunched", "Messaging"));
	},
	shareLaunched: function(what, resp) {
		if (!resp || resp.returnValue === false) {
			enyo.jihad.toast("info", what + " could not be opened.");
		}
	},
	shareCopy: function(page) {
		enyo.jihad.toast("info", enyo.jihad.setClipboard(page.url) ? "Address copied." : "The address could not be copied.");
	},
	//* A launcher entry that opens `page` in THIS variant (BrowserApp.addToLauncher). The
	//* launch point carries {url}, which applyLaunchParams reads like any other launch.
	shareAddToLauncher: function(page) {
		var base = String(window.location.href || "").replace(/^file:\/\//, "").replace(/[^\/]*$/, "");
		enyo.jihad.addLaunchPoint({
			id: enyo.jihad.appId(),
			title: page.title || page.url,
			icon: page.icon || (base + "icon.png"),
			params: {url: page.url}
		}, function(resp) {
			enyo.jihad.toast("info", (resp && resp.returnValue !== false) ? "Added to Launcher." : "The page could not be added to the Launcher.");
		});
	},

	// --- long-press menu (BrowserContextMenu.js parity) -----------------------
	//* JihadWebView.onHold: the user held on a link and/or an image. An image inside a
	//* link gets both groups, link entries first.
	showHoldMenu: function(inSender, inEvent) {
		var e = inEvent || {}, items = [];
		// T-709 (cavekit-email-phone-links.md R1): an email or phone link (the daemon's linkKind, T-707) has its own two
		// entries and none of the web link's
		if (e.linkUrl && e.linkKind === "email") {
			items.push({label: "Send Email",         action: "holdContactOpen"});
			items.push({label: "Copy Email Address", action: "holdContactCopy"});
		} else if (e.linkUrl && (e.linkKind === "tel" || e.linkKind === "sms")) {
			items.push({label: e.linkKind === "tel" ? "Call" : "Send Message", action: "holdContactOpen"});
			items.push({label: "Copy Phone Number", action: "holdContactCopy"});
		} else if (e.linkUrl) {
			items.push({label: "Open in New Card", action: "holdOpenInNewCard"});
			items.push({label: "Share Link",       action: "holdShareLink"});
			items.push({label: "Copy Address",     action: "holdCopyLink"});
		}
		if (e.imageUrl) {
			// T-691 (cavekit-image-menu.md R1): the image's entries under the names the three interfaces share, on the
			// daemon's getImageInfoAtPoint and saveImageAtPoint (T-687), no longer the download manager's second fetch
			items.push({label: "Copy Image",         action: "holdCopyImage"});
			items.push({label: "Copy Image Address", action: "holdCopyImageAddress"});
			items.push({label: "Copy To Photos",     action: "holdSaveImage"});
			items.push({label: "Share Image",        action: "holdShareImage"});
			items.push({label: "Set Wallpaper",      action: "holdSetWallpaper"});
		}
		if (!items.length) { return true; }
		this.openSheet(e.linkUrl ? (e.linkText || "Link") : (e.altText || "Image"), e.linkUrl || e.imageUrl, items, e, true);
		return true;
	},
	//* JihadWebView.onPageTap: a tap on the page takes the focus off the card's own fields, so the
	//* keyboard goes down, as it does on the Enyo card (by finger 2026-11-05: on Mochi the address
	//* field kept the caret and the keyboard stayed up). What is typed in the address field is not
	//* an address the user asked for: its change event on blur must not submit it.
	pageTapped: function() {
		if (this.$.loginSheet.getShowing()) { this.$.loginSheet.hide(); }   // T-683: the key stays
		var a = document.activeElement;
		if (a && (a.tagName === "INPUT" || a.tagName === "TEXTAREA")) {
			this._blurFromTap = true;   // its change event fires inside blur(): see addressEntered
			a.blur();
			this._blurFromTap = false;
		}
	},
	//* JihadWebView.onPageHold: a hold on anything that is not a link or an image went to the
	//* engine. Its answer arrives as a "page-hold" notification; every card of this variant
	//* hears that, so only the one waiting for it opens a menu.
	pageHoldPending: function(inSender, inEvent) {
		this._pageHold = Date.now();
		// ... and in the view's own pixels, for a link or image whose page had the hold first (T-691)
		this._holdView = inEvent ? {x: inEvent.pageX || 0, y: inEvent.pageY || 0,
			linkUrl: inEvent.linkUrl || "", linkText: inEvent.linkText || "", imageUrl: inEvent.imageUrl || "", altText: inEvent.altText || "",
			linkKind: inEvent.linkKind || "", linkCopy: inEvent.linkCopy || "", linkCopyRefused: inEvent.linkCopyRefused || ""} : {x: 0, y: 0};
		return true;
	},
	//* The engine's answer: {editable, selected}. What a desktop browser offers on a
	//* right-click — on a text field the editing commands, elsewhere the page's. The answer
	//* names no card, so it is taken only by the one that is on screen and passed a hold on
	//* within the last four seconds — which, a finger being in one place, is one card. (The
	//* answer normally takes 0.1-0.5 s; once, on a card started seconds earlier, it was not
	//* acted on at 2.5 s.)
	//* T-599: media started (on) or stopped (off); a stop waits 3 s before the screen may sleep again. The card's
	//* window property blockScreenTimeout (webOS 3, no privilege) is what holds the display.
	mediaPlaying: function(inOn) {
		this._mediaOn = !!inOn;
		this.mediaStateChanged();
	},
	//* T-602: a video plays or stopped: the lock's button while one plays; gone 3 s after it stops.
	videoPlaying: function(inOn) {
		this._videoOn = !!inOn;
		if (this._lockOffTimer) { clearTimeout(this._lockOffTimer); this._lockOffTimer = null; }
		if (inOn) { this.$.lockButton.show(); }
		else { this._lockOffTimer = setTimeout(enyo.bind(this, function() { this._lockOffTimer = null; this.dropScreenLock(); }), 3000); }
		this.mediaStateChanged();
	},
	//* The hold follows sound or a playing video, while the card is in front.
	mediaStateChanged: function() {
		var on = this._mediaOn || this._videoOn;
		if (this._mediaOffTimer) { clearTimeout(this._mediaOffTimer); this._mediaOffTimer = null; }
		if (on) { if (this._cardInFront !== false) { this.setScreenHold(true); } }
		else { this._mediaOffTimer = setTimeout(enyo.bind(this, function() { this._mediaOffTimer = null; if (!this._mediaOn && !this._videoOn) { this.setScreenHold(false); } }), 3000); }
	},
	//* The card's turns in front, from the Mojo bridge in index.html (sysmgr's stageActivated/Deactivated, show/hide).
	jihadStageActivated: function() {
		this._cardInFront = true;
		this.openLoginSheetOnce();   // T-683: an offer told while the card was behind
		this.$.view.cardActivated(true);   // T-580
		if (this._mediaOn || this._videoOn) { this.setScreenHold(true); }
		if (this._videoOn) { this.$.lockButton.show(); }   // the lock dropped on the way out comes back with a video still playing
	},
	jihadStageDeactivated: function() {
		this._cardInFront = false;
		this.$.loginSheet.hide();
		this.$.view.cardActivated(false);   // T-580
		this.setScreenHold(false);
		this.dropScreenLock();
	},
	// T-602: the screen lock (see the lockButton component)
	dropScreenLock: function() {
		this._locked = false;
		this.$.lockShield.hide(); this.$.lockNotice.hide(); this.$.lockButton.hide();
		this.$.lockButton.removeClass("jihad-lock-on");
	},
	lockButtonTap: function() {
		if (this._locked) { return this.lockShieldTap(); }
		this._locked = true;
		this.$.lockButton.addClass("jihad-lock-on");
		this.$.lockShield.show();
		this.showLockNotice("Screen locked", "locked");
		return true;
	},
	lockShieldTap: function() {
		if (this._locked && this._noticeStage !== "ask") { this.showLockNotice("Screen locked", "locked"); }
		return true;
	},
	lockNoticeTap: function() {
		if (this._noticeStage === "locked") { this.showLockNotice("Unlock controls? Tap again", "ask"); }
		else if (this._noticeStage === "ask") {
			this._locked = false;
			this.$.lockShield.hide(); this.$.lockNotice.hide();
			this.$.lockButton.removeClass("jihad-lock-on");
		}
		return true;
	},
	showLockNotice: function(inText, inStage) {
		this._noticeStage = inStage;
		this.$.lockNotice.setContent(inText);
		this.$.lockNotice.show();
		if (this._noticeTimer) { clearTimeout(this._noticeTimer); }
		this._noticeTimer = setTimeout(enyo.bind(this, function() { this._noticeTimer = null; this._noticeStage = null; this.$.lockNotice.hide(); }), 3000);
	},
	setScreenHold: function(inHold) {
		var hold = !!inHold;
		if (this._screenHeld === hold) { return; }
		if (!window.PalmSystem || typeof window.PalmSystem.setWindowProperties !== "function") { return; }
		this._screenHeld = hold;
		// an object, as Enyo 1's enyo.windows.setWindowProperties hands it over (a JSON string is ignored)
		try { window.PalmSystem.setWindowProperties({blockScreenTimeout: hold}); } catch (e) { enyo.log("[T-599] setWindowProperties failed: " + e); }
		enyo.log("[T-599] screen hold " + (hold ? "on" : "off"));
	},
	pageHold: function(text) {
		var at = this._pageHold, s = null, items = [];
		enyo.log("[hold] page-hold answer, " + (at ? (Date.now() - at) + " ms after the hold was passed on" : "no hold passed on"));
		this._pageHold = 0;
		if (!at || Date.now() - at > 4000 || (window.PalmSystem && window.PalmSystem.isActivated === false)) {
			// why an answer raised no menu (no address, no text of the page: the reason alone)
			enyo.log("[hold] page-hold answer not taken: " + (!at ? "no hold passed on" : (Date.now() - at > 4000 ? "older than 4 s (" + (Date.now() - at) + " ms)" : "card not active")));
			return;
		}
		try { s = enyo.json.parse(text); } catch (e) { s = null; }
		s = s || {};
		if (s.hit && !((this._holdView || {}).linkUrl || (this._holdView || {}).imageUrl)) { enyo.log("[hold] page-hold answer says a link or image, none remembered"); }
		// T-691: a link or image whose page listens for holds had its event first and left it alone: the hold menu the
		// card would have raised at once (cavekit-image-menu.md R1)
		var hv = this._holdView || {};
		if (s.hit && (hv.linkUrl || hv.imageUrl)) {
			this.showHoldMenu(this, {linkUrl: hv.linkUrl || "", linkText: hv.linkText || "", imageUrl: hv.imageUrl || "", altText: hv.altText || "",
				linkKind: hv.linkKind || "", linkCopy: hv.linkCopy || "", linkCopyRefused: hv.linkCopyRefused || "",
				pageX: hv.x || 0, pageY: hv.y || 0});
			return;
		}
		if (s.editable) {
			// A field that takes no edits (read-only, disabled) is for copying only.
			if (!s.readOnly) { items.push({label: "Paste", action: "pagePaste"}); }
			if (s.selected) {
				items.push({label: "Copy", action: "pageCopy"});
				if (!s.readOnly) { items.push({label: "Cut",  action: "pageCut"}); }
			}
			items.push({label: "Select All", action: "pageSelectAll"});
			this.openSheet("Text Field", "", items, {}, true);
			return;
		}
		if (s.selected) { items.push({label: "Copy", action: "pageCopy"}); }
		items.push({label: "Select All", action: "pageSelectAll"});
		if (this._canGoBack)    { items.push({label: "Back",    action: "goBack"}); }
		if (this._canGoForward) { items.push({label: "Forward", action: "goForward"}); }
		items.push({label: "Reload",       action: "pageReload"});
		items.push({label: "Add Bookmark", action: "addCurrentBookmark"});
		items.push({label: "Find on Page", action: "pageFind"});
		this.openSheet(this._title || "Page", this.url || "", items, {}, true);
	},
	pageSelectAll: function() { this.$.view.callBrowserAdapter("selectAll"); },
	//* Copy asks the engine for the selected text; it comes back by way of pageCopied. Cut is
	//* a copy, and then — only once the text is on the clipboard — the adapter's cut, which
	//* tells the engine to delete what it handed over. What the engine says about either is
	//* broadcast to every card, so the card remembers that it asked.
	pageCopy:      function() { this._copyAsked = {at: Date.now(), cut: false}; this.$.view.callBrowserAdapter("copy"); },
	pageCut:       function() { this._copyAsked = {at: Date.now(), cut: true};  this.$.view.callBrowserAdapter("copy"); },
	pageReload:    function() { this.$.view.callBrowserAdapter("reloadPage"); },
	pageFind:      function() { this.showFindBar(); },
	//* The copy this card asked for within the last five seconds, once.
	takeCopyAsked: function() {
		var a = this._copyAsked;
		this._copyAsked = null;
		return (a && Date.now() - a.at < 5000) ? a : null;
	},
	//* How a cut this card asked for ended ("Cut.", or why not): its to show, nobody else's.
	takeCutAsked: function() {
		var at = this._cutAsked;
		this._cutAsked = 0;
		return !!(at && Date.now() - at < 5000);
	},
	//* The engine has written the selected text where this card may load it: a one-call
	//* script in the app's own clip/ directory (a card can load a local file from nowhere
	//* else, and the clipboard is the card's to write). `name` is that file's name.
	pageCopied: function(name) {
		var asked = this.takeCopyAsked(), view = this.$.view, self = this, done = false;
		if (!asked || !/^copy-[0-9a-f-]+\.js$/.test(String(name))) { return; }
		var s = document.createElement("script");
		var failed = function() {
			if (done) { return; }
			done = true;
			window.jihadClip = null;
			enyo.jihad.toast("info", "The text could not be copied.");
		};
		window.jihadClip = function(text) {
			if (done) { return; }
			done = true;
			window.jihadClip = null;
			var set = enyo.jihad.setClipboard(String(text));
			enyo.log("[JIHAD-CLIP] copied " + String(text).length + " chars, clipboard set: " + set);
			if (!set) { enyo.jihad.toast("info", "The text could not be copied."); return; }
			// True from this moment whatever the cut does; "Cut." replaces it if the engine
			// confirms the deletion (the "page-cut" notification).
			enyo.jihad.toast("info", "Copied.");
			if (asked.cut) { self._cutAsked = Date.now(); view.callBrowserAdapter("cut"); }
		};
		s.onload = function() {
			if (s.parentNode) { s.parentNode.removeChild(s); }
			failed();                       // it loaded and never called: not a clip script
		};
		s.onerror = function() {
			if (s.parentNode) { s.parentNode.removeChild(s); }
			failed();
		};
		s.src = "clip/" + name;
		document.body.appendChild(s);
	},
	//* Paste: the clipboard is read here (only a card can) and typed into the focused field.
	//* Another app decides what is on the clipboard, so its size is bounded here; and one
	//* message to the engine holds 16 KB, so the text goes in pieces (enyo.jihad.pasteChunks).
	pagePaste: function() {
		var view = this.$.view;
		enyo.jihad.getClipboard(function(text) {
			var parts, i;
			enyo.log("[JIHAD-CLIP] paste read " + (text ? text.length : 0) + " chars");
			if (!text) { enyo.jihad.toast("info", "The clipboard is empty."); return; }
			if (text.length > 262144) { enyo.jihad.toast("info", "The clipboard holds too much text to paste here."); return; }
			parts = enyo.jihad.pasteChunks(String(text));
			// The sheet that offered Paste took the plugin's focus and the engine's field lost its own with it (the
			// emulated finger, 2026-10-24: `engine editorFocused=0` right after the hold). The daemon keeps the field
			// the hold was on and gives it its focus back when text arrives with no field focused (T-691). Until
			// 2026-11-30 this card clicked where the finger had been held instead: the keyboard goes down with the
			// sheet, the page scrolls, and with a field low on a page the click landed on what stood there by then.
			for (i = 0; i < parts.length; i++) { view.callBrowserAdapter("insertStringAtCursor", [parts[i]]); }
		});
	},
	//* Web addresses only, as window.open is: the new card opens the link as a typed address
	//* would, so a page's file: or data: link must not get there by a long-press.
	holdOpenInNewCard: function(e) {
		var url = String((e && e.linkUrl) || "");
		// the hit test cuts an address at 4096 bytes: one of that length is not whole and is not opened
		if (url.length >= 4096) { enyo.jihad.toast("info", "This address is too long to open in a new card."); return; }
		if (!/^(https?|ftp):/i.test(url)) { enyo.jihad.toast("info", "Only web addresses open in a new card."); return; }
		this.openCard({url: url});
	},
	holdShareLink:     function(e) { this.openShareSheet({title: e.linkText || e.linkUrl, url: e.linkUrl}); },
	holdCopyLink:      function(e) { this.shareCopy({url: e.linkUrl}); },
	//* T-709 (cavekit-email-phone-links.md R1): Send Email, Call or Send Message opens the link as a tap on it does, by
	//* the system's handoff (JihadWebView.urlRedirected). An address the hit test cut (4096 bytes) is not the link and
	//* is not opened.
	holdContactOpen: function(e) {
		var url = String((e && e.linkUrl) || "");
		// T-712: the hit test gives it as its app is handed it (under 4096 bytes); one it could not is the link as written,
		// refused here by the same rule (never opened raw)
		if (url.length >= 4096 || this.$.view.cleanPersonalLink(url, 4095) === null) { enyo.jihad.toast("info", "This link is too long to open from here; tap the link instead.", true); return; }
		this.$.view.urlRedirected(url);
	},
	//* T-709 (R2, R3): Copy Email Address or Copy Phone Number puts the daemon's copy (T-707: the addresses or numbers
	//* alone, joined by ", ") on the system clipboard; a refused copy (linkCopyRefused) leaves the clipboard as it was.
	//* Either is said. The words name the action alone: never an address or a number (R7).
	holdContactCopy: function(e) {
		var t = e || {}, email = t.linkKind === "email", copy = String(t.linkCopy || ""), why = String(t.linkCopyRefused || ""), word;
		if (copy.length > 4096) { why = "long"; }
		if (copy && !why) {
			word = enyo.jihad.setClipboard(copy) ? (email ? "Email address copied" : "Phone number copied")
				: (email ? "The email address could not be copied." : "The phone number could not be copied.");
		} else if (why === "none") {
			word = email ? "This link has no email address to copy." : "This link has no phone number to copy.";
		} else if (why === "unsafe") {
			word = email ? "This link's email address holds characters that cannot be copied." : "This link's phone number holds characters that cannot be copied.";
		} else if (why === "long") {
			word = email ? "This link's email addresses cannot be copied: the link is too long." : "This link's phone numbers cannot be copied: the link is too long.";
		} else {
			word = email ? "The email address could not be copied." : "The phone number could not be copied.";
		}
		enyo.jihad.toast("info", word, true);
	},
	//* The hold's point in the view's own pixels, as the adapter's point commands take it (it adds its scroll and
	//* divides by its zoom): the adapter's own hold event already gives it so (pageX = the document point times the
	//* zoom less the scroll: BrowserAdapter::msgHitTestResponse), as Enyo's context menu passes it.
	holdPoint: function(e) {
		return {x: Math.round(e.pageX || 0), y: Math.round(e.pageY || 0)};
	},
	//* T-691: the image saved by the daemon from what the engine already loaded (its cache, the page's cookies and
	//* referrer, data: and blob: images too) into DIR (/media/internal for Photos and the wallpaper, /tmp for a
	//* picture to share), its path handed to `then`; a failure said here.
	fetchImage: function(e, then, dir, failWord) {
		var p = this.holdPoint(e), done = false;
		// why, as the daemon tells it in the answer's path (the storage full or not there, the image gone): T-689
		var fail = function(why) {
			if (done) { return; }
			done = true;
			enyo.jihad.toast("info", String(failWord || "The image could not be saved.").replace(/\.$/, "") + (why ? ": " + why + "." : "."), true);
		};
		var view = this.$.view;
		view.saveImageAtPoint(p.x, p.y, dir || "/media/internal", function(ok, path) {
			if (done) {
				// an answer after the deadline is not lost: a wallpaper's scratch file is ended, a saved file said
				if (ok && path) { if (dir === "jihad:wallpaper") { view.saveImageAtPoint(0, 0, "jihad:done:" + path, function() {}); } else { then(path); } }
				return;
			}
			if (!ok || !path) { fail(ok ? "" : path); return; }
			done = true;
			then(path);
		});
		setTimeout(function() { fail(""); }, 60000);   // a daemon that does not answer: said, not silence
	},
	//* T-691 (cavekit-image-menu.md R3): the address of the source shown (srcset and <picture> chosen), the hold's own
	//* address only when the daemon gives none; a data: address over 4096 characters refused with a word.
	holdCopyImageAddress: function(e) {
		var p = this.holdPoint(e), self = this, done = false;
		// the hold's own address only when whole: the hit test cuts one at 4096 bytes
		var whole = function(u) { u = String(u || ""); return u.length >= 4096 ? "" : u; };
		var copy = function(src) {
			if (done) { return; }
			done = true;
			src = String(src || "");
			if (!src) { enyo.jihad.toast("info", "No image address was found there.", true); return; }
			if (src.length > 4096) { enyo.jihad.toast("info", "This image's address is too long to copy; use Copy Image instead.", true); return; }
			enyo.jihad.toast("info", enyo.jihad.setClipboard(src) ? "Image address copied" : "The image's address could not be copied.", true);
		};
		this.$.view.getImageInfoAtPoint(p.x, p.y, function(info) {
			copy(info && info.success && info.src ? info.src : whole(e.imageUrl));
		});
		setTimeout(function() { copy(whole(e.imageUrl)); }, 3000);
	},
	//* T-688: the picture onto the engine's clipboard, its address as the system's text (see the Enyo shell's copyImageClick)
	holdCopyImage: function(e) {
		var p = this.holdPoint(e), done = false;
		this.$.view.saveImageAtPoint(p.x, p.y, "jihad:clipboard", function(ok, src) {
			if (done) { return; }
			done = true;
			if (ok && src && enyo.jihad.setClipboard(String(src))) { enyo.jihad.toast("info", "Image copied", true); }
			else { enyo.jihad.toast("info", "The image could not be copied" + (!ok && src ? ": " + src + "." : "."), true); }
		});
		setTimeout(function() { if (!done) { done = true; enyo.jihad.toast("info", "The image could not be copied.", true); } }, 5000);
	},
	holdSaveImage: function(e) {
		this.fetchImage(e, function(path) {
			// where it went, in the Photos app's own terms: the media index's album for the top of the media storage
			enyo.jihad.toast("info", "Saved to Photos, in the album Miscellaneous", true);
		}, "/media/internal", "The image could not be saved to Photos.");
	},
	holdShareImage: function(e) {
		var self = this;
		this.fetchImage(e, function(path) {
			enyo.jihad.launch({id: "com.palm.app.email", params: {attachments: [{fullPath: path}]}},
				enyo.bind(self, "shareLaunched", "Email"));
		}, "/tmp", "The image could not be shared.");
	},
	//* T-689 (cavekit-image-menu.md R5): the daemon's scratch file ("jihad:wallpaper") is what the system's import reads,
	//* and "jihad:done:" has the daemon remove it once the system has its own copy or has refused it
	holdSetWallpaper: function(e) {
		var view = this.$.view;
		this.fetchImage(e, function(path) {
			var ended = false;
			var end = function(word) {
				if (ended) { return; }   // one word, one end: the system's answer or the half minute, whichever is first
				ended = true;
				view.saveImageAtPoint(0, 0, "jihad:done:" + path, function() {});
				enyo.jihad.toast("info", word, true);
			};
			setTimeout(function() { end("The wallpaper could not be set: the system could not use this image."); }, 30000);
			enyo.jihad.importWallpaper(path, function(resp) {
				if (!resp || resp.returnValue === false || !resp.wallpaper) {
					end("The wallpaper could not be set: the system could not use this image.");
					return;
				}
				enyo.jihad.setSystemPreferences({wallpaper: resp.wallpaper}, function(r2) {
					end((r2 && r2.returnValue !== false) ? "Wallpaper set" : "The wallpaper could not be set: the system could not use this image.");
				});
			});
		}, "jihad:wallpaper", "The wallpaper could not be set.");
	},
	//* Toolbar menu button opens the overflow menu.
	doBookmarks: function() { this.openMenuWith("library"); },

	// --- menu actions (APP_MENUS) -------------------------------------------
	//* Share ▸ Share Link: how to send the address (ShareLinkDialog parity).
	menuShareLink: function() {
		if (this.isTransientUrl(this.url)) { return; }
		this.openSheet("Share Link", this.url, [
			{label: "Email",           action: "shareByEmail"},
			{label: "Text Message",    action: "shareByMessage"},
			{label: "Copy Address",    action: "shareCopy"}
		], {title: this._title || this.url, url: this.url});
	},
	menuAddToLauncher: function() {
		if (this.isTransientUrl(this.url)) { return; }
		this.shareAddToLauncher({title: this._title || this.url, url: this.url});
	},
	menuBookmarks:   function() { this.$.menuPopup.hide(); this.hidePanels(); this.$.bookmarkList.open(); },
	menuHistory:     function() { this.$.menuPopup.hide(); this.hidePanels(); this.$.historyList.open(); },
	menuDownloads:   function() { this.$.menuPopup.hide(); this.hidePanels(); this.$.downloadList.open(); this.refreshDownloads(); },
	menuFind:        function() { this.$.menuPopup.hide(); this.showFindBar(); },

	// --- Reader View and Desktop Site (T-642 / T-645; Browser.js parity) ------
	// Both are asked of the engine by opening an address — about:reader and
	// about:desktopsite, see packaging/prefsui/content/jihadAboutReader.js and
	// jihadSiteMode.js — so nothing is added to the adapter's call set.
	//* The address an about:reader url shows as an article, or "" for any other url.
	readerOriginal: function(url) {
		var m = /^about:reader\?(?:[^#]*&)?url=([^&#]*)/i.exec(url || ""), u = "";
		try { u = m ? decodeURIComponent(m[1]) : ""; } catch (e) { u = ""; }
		return /^https?:\/\//i.test(u) ? u : "";
	},
	//* What the app menu offers for the page the engine has committed: reader is "enter" on
	//* an http(s) page, "leave" in the reader, "" anywhere else; desktop is "on"/"off" on an
	//* http(s) page (this card's state), "" anywhere else.
	pageToolState: function() {
		var url = this._committedUrl || "";
		var web = /^https?:\/\//i.test(url);
		return {
			reader: web ? "enter" : (this.readerOriginal(url) ? "leave" : ""),
			desktop: web ? (this._desktopSite ? "on" : "off") : ""
		};
	},
	//* Into the reader from an http(s) page; out of it to the page it shows. Out is a step
	//* Back when that is where the page is (the reader was entered from it in this card),
	//* so the page comes back as it was left; otherwise the page is opened.
	menuReader: function() {
		this.$.menuPopup.hide();
		var url = this._committedUrl || "", original = this.readerOriginal(url);
		if (original) {
			if (this._readerFrom === original && this._canGoBack) {
				this.$.view.callBrowserAdapter("goBack");
			} else {
				this.openUrl(original);
			}
		} else if (/^https?:\/\//i.test(url)) {
			this._readerFrom = url;
			this.openUrl("about:reader?url=" + encodeURIComponent(url));
		}
	},
	//* Desktop site for THIS card, on or off, and the page loaded again with it. The engine
	//* loads the page itself under its own address (the about: address is never committed),
	//* so the address bar is left alone: only the view is pointed at the request.
	menuDesktopSite: function() {
		this.$.menuPopup.hide();
		var url = this._committedUrl || "";
		if (!/^https?:\/\//i.test(url)) { return; }
		this._desktopSite = !this._desktopSite;
		this._pendingUrl = true;
		this.$.view.setUrl("about:desktopsite?on=" + (this._desktopSite ? "1" : "0") + "&url=" + encodeURIComponent(url));
		this.updateLock();
	},
	menuAddBookmark: function() { this.$.menuPopup.hide(); this.addCurrentBookmark(); },

	// --- print (BrowserApp.js printClick parity; see JihadPrintDialog.js) -----
	menuPrint: function() {
		this.$.menuPopup.hide();
		if (this.isTransientUrl(this.url)) {
			this.openDialog("Print", "Open a page first: there is nothing to print on the start page.");
			return;
		}
		this.$.printDialog.open();
	},
	printFind: function(inSender, inEvent) {
		var dialog = this.$.printDialog;
		enyo.jihad.own("findPrinters", inEvent && inEvent.address ? {address: inEvent.address} : {}, function(r) {
			if (!r || !r.returnValue) { dialog.notification("print-error", "Printing is not available in this build."); }
		});
		return true;
	},
	printPage: function(inSender, inEvent) {
		var dialog = this.$.printDialog;
		// The request goes over Luna and cannot say which page it means; the daemon prints
		// the page of the card that last said it has the user's attention.
		this.$.view.markActive();
		enyo.jihad.own("printPage", {printer: inEvent.printer}, function(r) {
			if (!r || !r.returnValue) { dialog.notification("print-error", "The page could not be sent to the printer."); }
		});
		return true;
	},
	//* The shared settings page, opened through the ordinary navigation path — no adapter
	//* call is added. Carries this card's current chrome settings so the page opens on what
	//* the user is actually using (cavekit-preferences-ui.md R4/R5).
	menuSettings: function() {
		this.$.menuPopup.hide();
		this.hidePanels();
		this.openUrl(enyo.jihadChrome.settingsUrl());
	},

	//* Hide every full-card overlay view.
	hidePanels: function() {
		this.$.bookmarkList.hide();
		this.$.historyList.hide();
		this.$.downloadList.hide();
		if (this.$.findBar.showing) { this.$.findBar.close(); }   // as Done: the page's match cleared
	},
	//* A list view selected an item (bookmark/history) — navigate to it.
	//* Start-page shortcuts.
	//* Render the start page's shortcut row from the stored list. Called again after
	//* Preferences saves, so an edit shows without relaunching the card.
	buildStartLinks: function() {
		var list = enyo.jihadChrome.loadLinks(), i;
		this.$.spLinks.destroyClientControls();
		for (i = 0; i < list.length; i++) {
			this.$.spLinks.createComponent({
				content: list[i].title,
				classes: "jihad-sp-link",
				// The target rides on the control, so one handler serves every row.
				linkUrl: list[i].url,
				ontap: "startLinkTapped"
			}, {owner: this});
		}
		// Only once there is a node to render into: create() runs before the app is
		// rendered, and the initial pass draws these with everything else.
		if (this.generated) { this.$.spLinks.render(); }
	},
	startLinkTapped: function(inSender) {
		if (inSender && inSender.linkUrl) { this.openUrl(inSender.linkUrl); }
	},

	navigateTo: function(inSender, inEvent) {
		var url = inEvent && inEvent.url;
		if (!url) { return; }
		this.hidePanels();
		this._lastSubmit = null;
		this.openUrl(url);
	},
	panelClosed: function() { /* the view hid itself; nothing else to do. */ },

	// --- find-in-page -------------------------------------------------------
	//* FindBar query -> the frozen findInPage adapter method (via this.find).
	findRequested: function(inSender, inEvent) {
		if (inEvent) { this.find(inEvent.value || "", !!inEvent.backwards); }
	},
	//* Done: the page's match is cleared (an empty word); the page stays where the match put it.
	findClosed: function() {
		// the page takes the bar's row back (`resize()` is this Enyo's name; `resized()` threw here, and the
		// page's match was never cleared: find round 2026-11-19)
		this.resize();
		this._findOut = 0;
		this.$.view.callBrowserAdapter("findInPage", [""]);
	},
	//* The answer carries no text (Codex review 2026-11-19: the notification channel is a public bus): this card takes one
	//* while it is in front with one of its searches out. The daemon answers in order: the last is the last search's.
	findResult: function(inText) {
		if (!this._findOut || this._cardInFront === false || !this.$.findBar.showing) { return; }
		this._findOut--;
		var r = null;
		try { r = JSON.parse(inText); } catch (e) { r = null; }
		if (r) { this.$.findBar.setResult(r); }
	},
	//* The menus and Ctrl+F: again while it shows, its word selected and the field focused.
	showFindBar: function() {
		if (this.$.findBar.showing) { this.$.findBar.refocus(); } else { this._findOut = 0; this.$.findBar.show(); this.resize(); }
	},

	// --- engine <select> popup ----------------------------------------------
	//* Present the daemon's option list (JihadWebView.onOpenSelect). One row per
	//* item, disabled rows dimmed and inert (the daemon enforces too — the row
	//* just must LOOK the part). Reply exactly once: a pick sends its index, a
	//* scrim tap sends -1 so the daemon releases the held element.
	showSelectPopup: function(inSender, inEvent) {
		var items = (inEvent && inEvent.items) || [];
		if (!items.length) { return true; }
		this._selectPopupId = inEvent.id;
		var box = this.$.selectBox;
		box.destroyClientControls();
		for (var i = 0; i < items.length; i++) {
			var disabled = items[i].isEnabled === false;
			box.createComponent({
				classes: "jihad-menu-item" + (disabled ? " jihad-select-disabled" : ""),
				content: items[i].text || "", allowHtml: false,
				_optIndex: disabled ? -1 : i, ontap: "selectPopupPick"
			}, {owner: this});
		}
		this.$.selectPopup.setShowing(true);
		box.render();
		this.positionSelectBox(inEvent.rect);
		return true;
	},
	//* Anchor the list under the tapped box: rect is in view px (the plugin blits
	//* 1:1), so add the view node's offset in the card, clamp to the card, and
	//* flip above the box when it would run off the bottom. No rect -> leave the
	//* CSS default position (same as the overflow menu).
	positionSelectBox: function(rect) {
		var box = this.$.selectBox, node = box.hasNode(), vnode = this.$.view.hasNode();
		if (!node || !vnode || !rect || typeof rect.bottom !== "number") { return; }
		var v = vnode.getBoundingClientRect();
		var w = node.offsetWidth, h = node.offsetHeight;
		var left = Math.max(0, v.left + (rect.left + rect.right) / 2 - w / 2);
		if (left + w > window.innerWidth) { left = Math.max(0, window.innerWidth - w); }
		var top = v.top + rect.bottom;
		if (top + h > window.innerHeight) {
			top = Math.max(0, v.top + rect.top - h);
		}
		box.applyStyle("left", left + "px");
		box.applyStyle("top", top + "px");
		box.applyStyle("right", "auto");
	},
	selectPopupPick: function(inSender) {
		var idx = inSender._optIndex;
		if (idx === undefined || idx < 0) { return true; }  // disabled row: popup stays up
		var id = this._selectPopupId;
		this._selectPopupId = null;
		this.$.selectPopup.setShowing(false);
		if (id != null) { this.$.view.callBrowserAdapter("selectPopupMenuItem", [id, idx]); }
		return true;                                        // don't bubble into selectPopupDismiss
	},
	selectPopupDismiss: function() {
		var id = this._selectPopupId;
		this._selectPopupId = null;
		this.$.selectPopup.setShowing(false);
		if (id != null) { this.$.view.callBrowserAdapter("selectPopupMenuItem", [id, -1]); }
		return true;
	},

	// --- engine-driven dialogs (present via JihadDialogs) -------------------
	// Each guards its payload: these are engine-driven callbacks, and a dialog
	// raised with no message must still present (and stay answerable) rather than
	// throw on a missing event object and leave the page blocked.
	showAlertDialog:   function(inSender, inEvent) { this.$.dialogs.showAlert((inEvent && inEvent.message) || ""); },
	showConfirmDialog: function(inSender, inEvent) { this.$.dialogs.showConfirm((inEvent && inEvent.message) || ""); },
	showPromptDialog:  function(inSender, inEvent) { this.$.dialogs.showPrompt((inEvent && inEvent.message) || "", (inEvent && inEvent.defaultValue) || ""); },
	showSSLDialog:     function(inSender, inEvent) { inEvent = inEvent || {}; this.$.dialogs.showSSL(inEvent.host, inEvent.code, inEvent.certFile); },
	showLoginDialog:   function(inSender, inEvent) { this.$.dialogs.showLogin((inEvent && inEvent.message) || ""); },
	//* The user answered a dialog -> hand the string args to the WebView, which
	//* writes them back down the adapter's YAP response pipe.
	answerDialog: function(inSender, inEvent) {
		this.$.view.sendDialogResponse((inEvent && inEvent.args) || ["0"]);
	},

	// --- bookmarks / history (Jihad db8 kinds) ------------------------------
	//* Bookmark the page on screen, with a thumbnail of it. The thumbnail is rendered by the
	//* DAEMON (it has the page's pixels) into this app's own directory (the only place a card
	//* may load an image from) and the record keeps its path. The view tells the daemon which
	//* page is meant by sending pageFocused down the adapter first — a Luna request carries no
	//* page. No thumbnail is not a failure: the bookmark is saved either way.
	addCurrentBookmark: function() {
		// Never bookmark the start page / an inline document (isTransientUrl).
		if (this.isTransientUrl(this.url)) { return; }
		var self = this, date = (new Date()).getTime();
		var rec = {
			_kind: enyo.jihad.kinds.bookmarks,
			title: this._title || this.url,
			url: this.url,
			date: date,
			lastVisited: date,
			defaultEntry: false,
			visitCount: 0,
			idx: null
		};
		function save() {
			enyo.jihad.dbPut([rec], function() {
				if (self.$.bookmarkList.getShowing()) { self.$.bookmarkList.load(); }
				enyo.jihad.toast("info", "Bookmark added.");
			});
		}
		this.$.view.markActive();
		enyo.jihad.own("saveThumbnail", {}, function(resp) {
			if (resp && resp.returnValue && resp.path) { rec.thumbnailFile = resp.path; }
			save();
		});
	},
	//* A bookmark was deleted from the list: its thumbnail goes with it.
	bookmarkDeleted: function(inSender, inEvent) {
		var it = inEvent && inEvent.item;
		if (it && it.thumbnailFile) { enyo.jihad.own("deleteThumbnail", {name: it.thumbnailFile}); }
	},
	//* BrowserApp.updateHistory parity: replace any prior row for this URL with a
	//* fresh one. Chained so the delete completes before the insert.
	updateHistory: function(title, url) {
		// The start page and any inline data: document are chrome, not visits.
		if (this.isTransientUrl(url)) { return; }
		// T-711 review F4: nor an empty card (a first load that ended in a handoff leaves about:blank), nor the same page
		// again (a load that ended in a handoff gives back the page it left), as Mojo's _historyUrl
		if (/^about:blank/i.test(url) || url === this._historyUrl) { return; }
		this._historyUrl = url;
		var rec = {
			_kind: enyo.jihad.kinds.history,
			url: url,
			title: title || url,
			date: (new Date()).getTime()
		};
		enyo.jihad.dbDelByQuery(enyo.jihad.kinds.history,
			[{prop: "url", op: "=", val: url}], function() {
				enyo.jihad.dbPut([rec]);
			});
	},
	clearBookmarks: function() {
		enyo.jihad.dbDelByQuery(enyo.jihad.kinds.bookmarks, null);
		enyo.jihad.own("clearThumbnails", {});
		this.$.bookmarkList.setItems([]);
	},
	//* Clear History: the saved list AND the engine's own back/forward history for this
	//* card (Browser.clearHistory parity) — otherwise Back still walks the pages the user
	//* just asked to forget. The engine sends no history update for a purge, so the two
	//* controls are set here; the next navigation reports the real state again.
	clearHistory: function() {
		this._historyUrl = null;   // the next visit is recorded, the page in front included
		enyo.jihad.dbDelByQuery(enyo.jihad.kinds.history, null);
		this.$.historyList.setItems([]);
		this.$.view.clearEngineHistory();
		this.$.back.addRemoveClass("disabled", true);
		this.$.forward.addRemoveClass("disabled", true);
	},

	// --- downloads ------------------------------------------------------------
	// Two sources, shown as one list (JihadDownloadList explains the two record shapes):
	// downloads a PAGE started, which the engine saves and reports over the adapter, and
	// files this card asked the system download manager to fetch.
	//
	// The engine's are the Enyo shell's "auto-started" downloads. That shell answers the
	// engine's hand-off by asking the download manager to fetch the URL — but this engine
	// saves the file itself as well, so there every such file is fetched TWICE (the
	// `name-1`, `name-2` copies in the downloads folder). Here the hand-off is not
	// answered: one fetch, by the engine, tracked from its own reports.
	ENGINE_DOWNLOADS_KEY: "jihad.mochi.downloads",
	ENGINE_DOWNLOADS_MAX: 40,
	loadEngineDownloads: function() {
		var list = null;
		try {
			list = window.localStorage ? enyo.json.parse(window.localStorage.getItem(this.ENGINE_DOWNLOADS_KEY) || "[]") : [];
		} catch (e) { list = null; }
		if (!list || !list.length) { return []; }
		// A transfer that was running when the card last closed did not finish under it.
		for (var i = 0; i < list.length; i++) {
			if (!list[i].completed && !list[i].failed) { list[i].failed = true; list[i].error = "interrupted"; }
		}
		return list;
	},
	saveEngineDownloads: function() {
		try {
			if (window.localStorage) {
				window.localStorage.setItem(this.ENGINE_DOWNLOADS_KEY,
					enyo.json.stringify(this.engineDownloads.slice(0, this.ENGINE_DOWNLOADS_MAX)));
			}
		} catch (e) { /* a full store must not break a download */ }
	},
	//* The record for `url`, newest first; created when `create` is set.
	engineDownloadFor: function(url, create) {
		for (var i = 0; i < this.engineDownloads.length; i++) {
			if (this.engineDownloads[i].url === url && !this.engineDownloads[i].completed) { return this.engineDownloads[i]; }
		}
		if (!create) { return null; }
		var rec = {engine: true, url: url, received: 0, total: 0, completed: false, failed: false, date: (new Date()).getTime()};
		this.engineDownloads.unshift(rec);
		return rec;
	},
	showDownloads: function() {
		this.$.downloadList.setDownloads(this.engineDownloads.concat(this.downloads));
		this.$.downloadList.renderList();
	},
	engineDownloadStart: function(inSender, inEvent) {
		var url = inEvent && inEvent.url;
		if (!url) { return; }
		var rec = this.engineDownloadFor(url, true);
		rec.failed = false; rec.error = ""; rec.received = 0;
		this.saveEngineDownloads();
		this.showDownloads();
		enyo.jihad.toast("info", "Download started.");
	},
	engineDownloadProgress: function(inSender, inEvent) {
		var rec = inEvent && this.engineDownloadFor(inEvent.url, true);
		if (!rec) { return; }
		rec.received = inEvent.received || 0;
		rec.total = inEvent.total || 0;
		// Not persisted per tick; redraw only while the list is on screen.
		if (this.$.downloadList.getShowing()) { this.showDownloads(); }
	},
	engineDownloadFinished: function(inSender, inEvent) {
		var rec = inEvent && this.engineDownloadFor(inEvent.url, true);
		if (!rec) { return; }
		rec.completed = true; rec.failed = false;
		rec.path = inEvent.path || "";
		rec.mimeType = inEvent.mimeType || "";
		if (rec.total) { rec.received = rec.total; }
		this.saveEngineDownloads();
		this.showDownloads();
		enyo.jihad.toast("info", "Download finished.");
	},
	engineDownloadError: function(inSender, inEvent) {
		var rec = inEvent && this.engineDownloadFor(inEvent.url, true);
		if (!rec) { return; }
		rec.failed = true;
		rec.error = inEvent.message || "";
		this.saveEngineDownloads();
		this.showDownloads();
		enyo.jihad.toast("info", "Download failed.");
	},
	refreshDownloads: function() {
		var self = this;
		this.showDownloads();
		enyo.jihad.downloadHistory(enyo.jihad.appId(), function(resp) {
			var items = (resp && resp.items) || [];
			var list = [];
			for (var i = 0, d; (d = items[i]); i++) {
				if (d.state === "completed" && d.fileExistsOnFilesys && d.recordString) {
					try { list.push(enyo.json.parse(d.recordString)); } catch (e) { /* skip */ }
				}
			}
			self.downloads = list;
			self.showDownloads();
		});
	},
	openDownload: function(inSender, inEvent) {
		var d = inEvent && inEvent.item;
		if (d && d.engine) {
			if (d.completed && !d.failed && d.path) { enyo.jihad.launch({target: "file://" + d.path}); }
			return;
		}
		// BrowserApp.openDownloadedFile parity: completed, not aborted, not interrupted.
		if (d && d.completed && !d.aborted && !d.interrupted) {
			enyo.jihad.launch({target: (d.destPath || "") + (d.destFile || "")});
		}
	},
	cancelDownload: function(inSender, inEvent) {
		var d = inEvent && inEvent.item;
		if (d && d.ticket) { enyo.jihad.cancelDownload(d.ticket); }
	},
	//* Fetch a failed download again. An engine download is re-driven the way it began —
	//* by loading its address, which the engine turns into a save again; the failed record
	//* is dropped so the new attempt is the only row for that file.
	retryDownload: function(inSender, inEvent) {
		var d = inEvent && inEvent.item;
		if (!d) { return; }
		if (d.engine) {
			var i = enyo.indexOf(d, this.engineDownloads);
			if (i >= 0) { this.engineDownloads.splice(i, 1); }
			this.saveEngineDownloads();
			this.showDownloads();
			this.$.view.load(d.url);
			return;
		}
		var target = d.target || d.url;
		if (target) {
			var self = this;
			enyo.jihad.fetchToDownloads(target, function(resp) {
				if (resp && resp.completed) { self.refreshDownloads(); }
			});
		}
	},
	clearDownloads: function() {
		enyo.jihad.clearDownloads(enyo.jihad.appId());
		this.downloads = [];
		this.engineDownloads = [];
		this.saveEngineDownloads();
		this.$.downloadList.setDownloads([]);
	},

	// --- generic info dialog ------------------------------------------------
	openDialog: function(inTitle, inMessage) {
		this.$.dialogTitle.setContent(inTitle || "");
		this.$.dialogMessage.setContent(inMessage || "");
		this.$.dialog.show();
	},
	closeDialog: function() { this.$.dialog.hide(); }
});
